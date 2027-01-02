/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KPUBLICTRANSPORT_CONTRIBUTOR_H
#define KPUBLICTRANSPORT_CONTRIBUTOR_H

#include "kpublictransportcontribute_export.h"

#include <QObject>

#include <memory>

namespace KPublicTransport {
class JourneySection;
class ContributorPrivate;
class Manager;

/** Contribute crowd-sourced (real-time) data for a trip.
 *  @since 27.04
 */
class KPUBLICTRANSPORTCONTRIBUTE_EXPORT Contributor : public QObject
{
    Q_OBJECT
    Q_PROPERTY(Status status READ status NOTIFY statusChanged)
    Q_PROPERTY(KPublicTransport::JourneySection trip READ trip WRITE setTrip NOTIFY tripChanged)

    Q_PROPERTY(KPublicTransport::Manager* manager READ manager WRITE setManager NOTIFY managerChanged)

public:
    explicit Contributor(QObject *parent = nullptr);
    ~Contributor();

    [[nodiscard]] KPublicTransport::Manager* manager() const;
    void setManager(KPublicTransport::Manager *manager);

    enum Status {
        Inactive, ///< contributing data is not active
        Active, ///< data is being contributed
        NoTrip, ///< no backend was able to identify the current trip
        NotWanted, ///< no backend wants data for the current trip
    };
    Q_ENUM(Status)
    [[nodiscard]] Status status() const;

    [[nodiscard]] JourneySection trip() const;
    /** The trip for which we have crowd-sourced data.
     *  Changing this cancels ongoing contribution.
     */
    void setTrip(const KPublicTransport::JourneySection &trip);

    /** Provide a current GNSS reading.
     *  @param latitude in degree, WGS 84
     *  @param longitude in degree, WGS 84
     *  @param timestamp time of the GNSS reading (ie. not the current time)
     *  @param accuracy accuracy of the GNSS reading in meters, @c NAN for unknown.
     */
    Q_INVOKABLE void updatePosition(double latitude, double longitude, const QDateTime &timestamp, double accuracy = NAN);

    /** Starts contributing data. */
    Q_INVOKABLE void start();
    /** Stops contributing data. */
    Q_INVOKABLE void reset();

Q_SIGNALS:
    void statusChanged();
    void tripChanged();
    void managerChanged();

private:
    void setStatus(Status status);
    void startBackends();
    std::unique_ptr<ContributorPrivate> d;
};

}

#endif // KPUBLICTRANSPORT_CONTRIBUTOR_H
