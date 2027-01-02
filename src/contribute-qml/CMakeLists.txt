# SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

ecm_add_qml_module(kpublictransportcontributeqmlplugin
    URI "org.kde.kpublictransport.contribute"
    VERSION 1.0
    GENERATE_PLUGIN_SOURCE
    DEPENDENCIES "org.kde.kpublictransport"
)

target_sources(kpublictransportcontributeqmlplugin PRIVATE
    types.h
)

target_link_libraries(kpublictransportcontributeqmlplugin PRIVATE Qt::Qml KPublicTransportContribute)

ecm_finalize_qml_module(kpublictransportcontributeqmlplugin DESTINATION ${KDE_INSTALL_QMLDIR} EXPORT KPublicTransportTargets)
