/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "transitousbackend_p.h"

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
    m_tripId = trip.identifier("transitous");
    if (!m_tripId.isEmpty()) {
        checkWanted();
        return;
    }

    // resolve online if we don't have a trip id yet
    TripRequest tripReq(trip);
    tripReq.setBackendIds({u"un_transitous"_s});
    auto tripReply = manager()->queryTrip(tripReq);
    connect(tripReply, &TripReply::finished, this, [tripReply, this]() {
        tripReply->deleteLater();
        switch (tripReply->error()) {
            case TripReply::NoError:
                m_tripId = tripReply->trip().identifier("transitous");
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
    qDebug() << obj;

    auto req = makeRequest(QUrl(u"https://crowdsourcing.transitous.org/api/v1/check_wanted"_s)); // TODO configurable endpoint
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json"_ba);
    auto reply = nam()->post(req, QJsonDocument(obj).toJson(QJsonDocument::Compact));
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << reply->error() << reply->errorString();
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
        qDebug() << "Still resolving trip and checking whether contributions are wanted, ignoring position data";
        return;
    }

    QJsonObject obj{{
        {"motis_trip_id"_L1, m_tripId},
        {"position"_L1, QJsonObject{
            {"lat"_L1, latitude},
            {"lon"_L1, longitude},
        }},
        {"timestamp"_L1, timestamp.toSecsSinceEpoch()},
        {"radius"_L1, accuracy}, // TODO
    }};
    qDebug() << obj;

    auto req = makeRequest(QUrl(u"https://crowdsourcing.transitous.org/api/v1/submit"_s)); // TODO configurable endpoint
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json"_ba);
    auto reply = nam()->post(req, QJsonDocument(obj).toJson(QJsonDocument::Compact));
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) { // TODO ignore transient errors
            qWarning() << reply->error() << reply->errorString();
            Q_EMIT finished(NetworkError);
            return;
        }
    });
}
