/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "contributor.h"

#include "logging.h"
#include "transitousbackend_p.h"

#include "../lib/standardpaths_p.h"

#include <KPublicTransport/Journey>
#include <KPublicTransport/Manager>

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMetaProperty>

using namespace Qt::Literals;
using namespace KPublicTransport;

static inline void initResources()
{
    Q_INIT_RESOURCE(contributor);
}

class KPublicTransport::ContributorPrivate
{
public:
    Manager *m_mgr = nullptr;

    JourneySection m_trip;
    Contributor::Status m_status = Contributor::Inactive;

    std::vector<AbstractBackend*> m_backends;
};

Contributor::Contributor(QObject *parent)
    : QObject(parent)
    , d(std::make_unique<ContributorPrivate>())
{
    initResources();
}

Contributor::~Contributor() = default;

Manager* Contributor::manager() const
{
    return d->m_mgr;
}

void Contributor::setManager(KPublicTransport::Manager *manager)
{
    if (d->m_mgr == manager) {
        return;
    }
    d->m_mgr = manager;
    Q_EMIT managerChanged();
}

Contributor::Status Contributor::status() const
{
    return d->m_status;
}

void Contributor::setStatus(Status status)
{
    if (d->m_status == status) {
        return;
    }

    d->m_status = status;
    Q_EMIT statusChanged();
}

JourneySection Contributor::trip() const
{
    return d->m_trip;
}

void Contributor::setTrip(const JourneySection &trip)
{
    reset();
    d->m_trip = trip;
    Q_EMIT tripChanged();
}

void Contributor::updatePosition(double latitude, double longitude, const QDateTime &timestamp, double accuracy)
{
    for (auto backend : d->m_backends) {
        backend->updatePosition(latitude, longitude, timestamp, accuracy);
    }
}

void Contributor::start()
{
    reset();
    if (!d->m_mgr) {
        qCWarning(Log) << "Contributor needs a Manager before being able to start.";
        return;
    }

    startBackends();
    for (auto backend : d->m_backends) {
        backend->resolveTrip(d->m_trip);
    }

    setStatus(Active);
}

void Contributor::reset()
{
    qDeleteAll(d->m_backends);
    d->m_backends.clear();
    setStatus(Inactive);
}

void Contributor::startBackends()
{
    const auto configFileName = StandardPaths::locateFile(u"contribution/config.json"_s);
    QFile configFile(configFileName);
    if (!configFile.open(QFile::ReadOnly)) {
        qCWarning(Log) << configFile.errorString() << configFile.fileName();
        return;
    }

    QJsonParseError error;
    const auto config = QJsonDocument::fromJson(configFile.readAll(), &error).object();
    if (error.error != QJsonParseError::NoError) {
        qCWarning(Log) << configFileName << error.errorString();
        return;
    }

    const auto backends = config.value("backends"_L1).toArray();
    for (const auto &backendV : backends) {
        const auto backendObj = backendV.toObject();
        const auto type = backendObj.value("type"_L1);

        AbstractBackend *b = nullptr;
        if (type == "Transitous"_L1) {
            b = new TransitousBackend(this);
        }

        if (!b) {
            qCWarning(Log) << "Unknown contribution backend type" << type;
            continue;
        }

        const auto backendConfig = backendObj.value("config"_L1).toObject();
        for (const auto &[key, value] : backendConfig.asKeyValueRange()) {
            const auto idx = b->metaObject()->indexOfProperty(key.toString().toUtf8().constData());
            if (idx < 0) {
                qCWarning(Log) << "Unknown backend setting:" << key;
                continue;
            }
            const auto mp = b->metaObject()->property(idx);
            mp.writeOnGadget(b, value.toVariant());
        }

        d->m_backends.push_back(b);
        connect(b, &AbstractBackend::finished, this, [this, b](AbstractBackend::Error error) {
            const auto it = std::ranges::find(d->m_backends, b);
            if (it != d->m_backends.end()) {
                (*it)->deleteLater();
                d->m_backends.erase(it);
            }
            if (d->m_backends.empty()) {
                switch (error) {
                    case AbstractBackend::InvalidConfiguration:
                    case AbstractBackend::NetworkError:
                        setStatus(Inactive);
                        break;
                    case AbstractBackend::NotWanted:
                        setStatus(NotWanted);
                        break;
                    case AbstractBackend::UnknownTrip:
                        setStatus(NoTrip);
                        break;
                }
                Q_EMIT statusChanged();
            }
        });
    }
}

#include "moc_contributor.cpp"
