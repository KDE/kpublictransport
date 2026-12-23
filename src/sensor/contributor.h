/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KPUBLICTRANSPORT_CONTRIBUTOR_H
#define KPUBLICTRANSPORT_CONTRIBUTOR_H

#include "kpublictransportsensor_export.h"

#include <QObject>

#include <memory>

namespace KPublicTransport {
class JourneySection;
class ContributorPrivate;
class Manager;

/** Contribute crowd-sourced (real-time) data for a trip.
 */
class KPUBLICTRANSPORTSENSOR_EXPORT Contributor : public QObject
{
    Q_OBJECT
    Q_PROPERTY(Status status READ status NOTIFY statusChanged)
    Q_PROPERTY(KPublicTransport::JourneySection trip READ trip)

    Q_PROPERTY(KPublicTransport::Manager* manager READ manager WRITE setManager)

public:
    explicit Contributor(QObject *parent = nullptr);
    ~Contributor();

    [[nodiscard]] KPublicTransport::Manager* manager() const;
    void setManager(KPublicTransport::Manager *manager);

    enum Status {
        NoTrip,
        Active,
        Inactive,
        NotWanted,
    };
    Q_ENUM(Status)
    [[nodiscard]] Status status() const;

    [[nodiscard]] JourneySection trip() const;
    void setTrip(const KPublicTransport::JourneySection &trip);

    Q_INVOKABLE void updatePosition(double latitude, double longitude, const QDateTime &timestamp, double accuracy = NAN);

    Q_INVOKABLE void start();
    Q_INVOKABLE void reset();

Q_SIGNALS:
    void statusChanged();

private:
    std::unique_ptr<ContributorPrivate> d;
};

}

#endif // KPUBLICTRANSPORT_CONTRIBUTOR_H
