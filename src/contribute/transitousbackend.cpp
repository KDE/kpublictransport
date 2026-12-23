/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "transitousbackend_p.h"

#include "logging.h"

#include <KPublicTransport/Journey>
#include <KPublicTransport/Manager>
#include <KPublicTransport/TripReply>
#include <KPublicTransport/TripRequest>

#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>

using namespace Qt::Literals;
using namespace KPublicTransport;

TransitousBackend::TransitousBackend(Contributor *parent)
    : AbstractBackend(parent)
{
}

TransitousBackend::~TransitousBackend() = default;

void TransitousBackend::resolveTrip(const JourneySection &trip)
{
    if (m_baseUrl.isEmpty() || m_identifierType.isEmpty() || m_backendId.isEmpty()) {
        Q_EMIT finished(InvalidConfiguration);
        return;
    }

    m_tripId = trip.identifier(m_identifierType);
    if (!m_tripId.isEmpty()) {
        checkWanted();
        return;
    }

    // resolve online if we don't have a trip id yet
    TripRequest tripReq(trip);
    tripReq.setBackendIds({m_backendId});
    auto tripReply = manager()->queryTrip(tripReq);
    tripReply->setParent(this);
    connect(tripReply, &TripReply::finished, this, [tripReply, this]() {
        tripReply->deleteLater();
        switch (tripReply->error()) {
            case TripReply::NoError:
                m_tripId = tripReply->trip().identifier(m_identifierType);
                if (m_tripId.isEmpty()) {
                    Q_EMIT finished(UnknownTrip);
                } else {
                    checkWanted();
                }
                break;
            case TripReply::InvalidRequest:
            case TripReply::NotFoundError:
                Q_EMIT finished(UnknownTrip);
                break;
            case TripReply::NoBackend:
            case TripReply::NetworkError:
            case TripReply::UnknownError:
                Q_EMIT finished(NetworkError);
                break;
        }
    });
}

void TransitousBackend::checkWanted()
{
    QJsonObject obj{{
        {"motis_trip_id"_L1, m_tripId},
    }};
    qCDebug(Log) << obj;

    auto req = makeRequest("/api/v1/check_wanted"_L1);
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json"_ba);
    auto reply = nam()->post(req, QJsonDocument(obj).toJson(QJsonDocument::Compact));
    reply->setParent(this);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            qCWarning(Log) << reply->error() << reply->errorString();
            Q_EMIT finished(NetworkError);
            return;
        }

        const auto obj = QJsonDocument::fromJson(reply->readAll()).object();
        m_wanted = obj.value("wanted"_L1).toBool(false);
        if (!m_wanted) {
            Q_EMIT finished(NotWanted);
        }
    });
}

void TransitousBackend::updatePosition(double latitude, double longitude, const QDateTime &timestamp, double accuracy)
{
    if (m_tripId.isEmpty() || !m_wanted) {
        qCInfo(Log) << "Still resolving trip and checking whether contributions are wanted, ignoring position data";
        return;
    }

    QJsonObject obj{{
        {"motis_trip_id"_L1, m_tripId},
        {"position"_L1, QJsonObject{
            {"lat"_L1, latitude},
            {"lon"_L1, longitude},
        }},
        {"timestamp"_L1, timestamp.toSecsSinceEpoch()},
    }};
    if (!std::isnan(accuracy)) {
        obj["radius"_L1] = accuracy;
    }
    qCDebug(Log) << obj;

    auto req = makeRequest("/api/v1/submit"_L1);
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json"_ba);
    auto reply = nam()->post(req, QJsonDocument(obj).toJson(QJsonDocument::Compact));
    reply->setParent(this);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) { // TODO ignore transient errors
            qCWarning(Log) << reply->error() << reply->errorString();
            Q_EMIT finished(NetworkError);
            return;
        }
    });
}

QNetworkRequest TransitousBackend::makeRequest(QLatin1StringView path) const
{
    QUrl url(m_baseUrl);
    url.setPath(path);
    return AbstractBackend::makeRequest(url);
}
