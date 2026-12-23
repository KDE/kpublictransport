/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "contributor.h"

#include "transitousbackend_p.h"

#include <KPublicTransport/Journey>
#include <KPublicTransport/Manager>

using namespace KPublicTransport;

class KPublicTransport::ContributorPrivate
{
public:
    Manager *m_mgr = nullptr;

    JourneySection m_trip;
    Contributor::Status m_status = Contributor::NoTrip;

    std::vector<AbstractBackend*> m_backends;
};

Contributor::Contributor(QObject *parent)
    : QObject(parent)
    , d(std::make_unique<ContributorPrivate>())
{
}

Contributor::~Contributor() = default;

Manager* Contributor::manager() const
{
    return d->m_mgr;
}

void Contributor::setManager(KPublicTransport::Manager *manager)
{
    d->m_mgr = manager;
}

Contributor::Status Contributor::status() const
{
    return d->m_status;
}

JourneySection Contributor::trip() const
{
    return d->m_trip;
}

void Contributor::setTrip(const JourneySection &trip)
{
    // TODO
    d->m_trip = trip;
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
        qWarning() << "Contributor needs a Manager before being able to start.";
        return;
    }

    d->m_backends.emplace_back(new TransitousBackend(this));
    for (auto backend : d->m_backends) {
        connect(backend, &AbstractBackend::finished, this, [this, backend](AbstractBackend::Error error) {
            const auto it = std::ranges::find(d->m_backends, backend);
            if (it != d->m_backends.end()) {
                (*it)->deleteLater();
                d->m_backends.erase(it);
            }
            if (d->m_backends.empty()) {
                switch (error) {
                    case AbstractBackend::NetworkError:
                        d->m_status = Inactive;
                        break;
                    case AbstractBackend::NotWanted:
                        d->m_status = NotWanted;
                        break;
                    case AbstractBackend::UnknownTrip:
                        d->m_status = NoTrip;
                        break;
                }
                Q_EMIT statusChanged();
            }
        });
    }

    for (auto backend : d->m_backends) {
        backend->resolveTrip(d->m_trip);
    }

    // TODO
    d->m_status = Active;
}

void Contributor::reset()
{
    qDeleteAll(d->m_backends);
    d->m_backends.clear();
    d->m_status = Inactive; // TODO
}

#include "moc_contributor.cpp"
