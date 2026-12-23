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

class AbstractBackend : public QObject
{
    Q_OBJECT
public:
    explicit AbstractBackend(Contributor *parent);
    ~AbstractBackend();

    virtual void resolveTrip(const JourneySection &trip) = 0;
    virtual void updatePosition(double latitude, double longitude, const QDateTime &timestamp, double accuracy) = 0;

    enum Error {
        NetworkError,
        UnknownTrip,
        NotWanted,
    };

Q_SIGNALS:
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
