/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include <KPublicTransport/Contributor>
#include <KPublicTransport/Journey>
#include <KPublicTransport/Manager>

#include <QSignalSpy>
#include <QTest>
#include <QTimeZone>

using namespace Qt::Literals;
using namespace KPublicTransport;

class ContributorTest : public QObject
{
    Q_OBJECT
private Q_SLOTS:
    static void testWithId()
    {
        Manager mgr;

        Contributor c;
        QCOMPARE(c.status(), Contributor::Inactive);
        QSignalSpy stateSpy(&c, &Contributor::statusChanged);

        c.setManager(&mgr);

        JourneySection jny;
        jny.setIdentifier(u"transitous"_s, u"20261224_15:27_de-DELFI_3529408188"_s);
        c.setTrip(jny);

        c.start();
        c.updatePosition(52.0, 13.0, QDateTime::currentDateTimeUtc(), 100.0);
        QVERIFY(stateSpy.wait());
        QCOMPARE(c.status(), Contributor::NotWanted);
    }

    static void testWithoutId()
    {
        Manager mgr;

        Contributor c;
        QCOMPARE(c.status(), Contributor::Inactive);
        QSignalSpy stateSpy(&c, &Contributor::statusChanged);

        c.setManager(&mgr);

        JourneySection jny;
        jny.setMode(JourneySection::PublicTransport);
        Location from;
        from.setType(Location::Stop);
        from.setName(u"Berlin Hbf"_s);
        from.setCoordinate(52.525006, 13.369476);
        jny.setFrom(from);
        Location to;
        to.setType(Location::Stop);
        to.setName(u"Hamburg Dammtor"_s);
        to.setCoordinate(53.560945, 9.989885);
        jny.setTo(to);
        Line line;
        line.setMode(Line::Train);
        Route route;
        route.setLine(line);
        route.setDirection(u"Hamburg-Altona"_s);
        route.setName(u"ICE 870"_s);
        jny.setRoute(route);
        jny.setScheduledDepartureTime(QDateTime({2026, 12, 27}, {8, 38}, QTimeZone("Europe/Berlin")));
        jny.setScheduledArrivalTime(QDateTime({2026, 12, 27}, {10, 31}, QTimeZone("Europe/Berlin")));
        c.setTrip(jny);

        QCOMPARE(c.status(), Contributor::Inactive);
        c.start();
        QCOMPARE(c.status(), Contributor::Active);
        stateSpy.clear();
        c.updatePosition(52.0, 13.0, QDateTime::currentDateTimeUtc(), 100.0);
        QVERIFY(stateSpy.wait());
        QCOMPARE_NE(c.status(), Contributor::Active);
    }
};

QTEST_GUILESS_MAIN(ContributorTest)

#include "contributortest.moc"
