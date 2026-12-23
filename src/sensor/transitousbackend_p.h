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

class TransitousBackend : public AbstractBackend
{
    Q_OBJECT
public:
    explicit TransitousBackend(Contributor *parent);
    ~TransitousBackend();

    void resolveTrip(const JourneySection &trip) override;
    void checkWanted();
    void updatePosition(double latitude, double longitude, const QDateTime &timestamp, double accuracy) override;

private:
    QString m_tripId;
    bool m_wanted = false;
};

}

#endif
