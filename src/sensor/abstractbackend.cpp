/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "abstractbackend_p.h"

#include "contributor.h"

#include "../lib/http/useragent_p.h"

#include <KPublicTransport/Manager>

#include <QNetworkRequest>

using namespace KPublicTransport;

AbstractBackend::AbstractBackend(Contributor *parent)
    : QObject(parent)
    , m_contributor(parent)
{
}

AbstractBackend::~AbstractBackend() = default;

const Manager* AbstractBackend::manager() const
{
    return m_contributor->manager();
}

QNetworkAccessManager* AbstractBackend::nam() const
{
    return m_contributor->manager()->networkAccessManager();
}

QNetworkRequest AbstractBackend::makeRequest(const QUrl &url) const
{
    QNetworkRequest req (url);
    req.setHeader(QNetworkRequest::UserAgentHeader, Http::userAgent());
    return req;
}
