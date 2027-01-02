/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KPUBLICTRANSPORT_CONTRIBUTE_TYPES_H
#define KPUBLICTRANSPORT_CONTRIBUTE_TYPES_H

#include <KPublicTransport/Contributor>

#include <QQmlEngine>

struct ContributorForeign {
    Q_GADGET
    QML_NAMED_ELEMENT(Contributor)
    QML_FOREIGN(KPublicTransport::Contributor)
};

#endif
