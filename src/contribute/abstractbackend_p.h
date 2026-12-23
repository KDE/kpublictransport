/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KPUBLICTRANSPORT_ABSTRACTBACKEND_H
#define KPUBLICTRANSPORT_ABSTRACTBACKEND_H

#include <QObject>

class QNetworkAccessManager;
class QNetworkRequest;

namespace KPublicTransport {

class Contributor;
class JourneySection;
class Manager;

/** Base class for crowd-sourcing data collection backends.
 *  Add @c Q_PROPERTY for configuration settings in subclasses, those
 *  are autmatically loaded from config.json.
 */
class AbstractBackend : public QObject
{
    Q_OBJECT
public:
    explicit AbstractBackend(Contributor *parent);
    ~AbstractBackend();

    virtual void resolveTrip(const JourneySection &trip) = 0;
    virtual void updatePosition(double latitude, double longitude, const QDateTime &timestamp, double accuracy) = 0;

    enum Error {
        InvalidConfiguration,
        NetworkError,
        UnknownTrip,
        NotWanted,
    };

Q_SIGNALS:
    /** Emitted when the backend cannot or does not want to handle the current trip.
     *  The backend instance is deleted afterwards.
     */
    void finished(Error error);

protected:
    [[nodiscard]] const Manager* manager() const;
    [[nodiscard]] QNetworkAccessManager* nam() const;

    [[nodiscard]] QNetworkRequest makeRequest(const QUrl &url) const;

private:
    const Contributor *m_contributor;
};

}

#endif
