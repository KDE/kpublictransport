/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KPUBLICTRANSPORT_TRANSITOUSBACKEND_H
#define KPUBLICTRANSPORT_TRANSITOUSBACKEND_H

#include "abstractbackend_p.h"

#include <QString>

namespace KPublicTransport {

class JourneySection;

/** Crowd-sourcing backend for the Transitous GPS collector service.
 *  @see https://codeberg.org/transitous/transitous-gps-collector
 */
class TransitousBackend : public AbstractBackend
{
    Q_OBJECT
    Q_PROPERTY(QString url MEMBER m_baseUrl)
    Q_PROPERTY(QString identifierType MEMBER m_identifierType)
    Q_PROPERTY(QString backendId MEMBER m_backendId)

public:
    explicit TransitousBackend(Contributor *parent);
    ~TransitousBackend();

    void resolveTrip(const JourneySection &trip) override;
    void checkWanted();
    void updatePosition(double latitude, double longitude, const QDateTime &timestamp, double accuracy) override;

private:
    [[nodiscard]] QNetworkRequest makeRequest(QLatin1StringView path) const;

    QString m_tripId;
    bool m_wanted = false;

    QString m_baseUrl;
    QString m_identifierType;
    QString m_backendId;
};

}

#endif
