# SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

add_library(KPublicTransportContribute)
qt_extract_metatypes(KPublicTransportContribute OUTPUT_FILES METATYPES_FILE)
get_filename_component(METATYPES_FILE_NAME ${METATYPES_FILE} NAME)
target_sources(KPublicTransportContribute INTERFACE $<INSTALL_INTERFACE:${KDE_INSTALL_QTMETATYPESDIR}/${METATYPES_FILE_NAME}>)

target_sources(KPublicTransportContribute PRIVATE
    abstractbackend.cpp
    contributor.cpp
    contributor.qrc
    transitousbackend.cpp
)

ecm_qt_declare_logging_category(KPublicTransportContribute
    HEADER logging.h
    IDENTIFIER KPublicTransport::Log
    CATEGORY_NAME org.kde.kpublictransport.contribute
    DESCRIPTION "KPublicTransport crowd-sourcing"
    EXPORT KPUBLICTRANSPORTCONTRIBUTE
)

generate_export_header(KPublicTransportContribute BASE_NAME KPublicTransportContribute)
set_target_properties(KPublicTransportContribute PROPERTIES
    VERSION ${KPUBLICTRANSPORT_VERSION}
    SOVERSION ${KPUBLICTRANSPORT_SOVERSION}
)
target_include_directories(KPublicTransportContribute PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>")
target_include_directories(KPublicTransportContribute INTERFACE "$<INSTALL_INTERFACE:${KPUBLICTRANSPORT_INSTALL_INCLUDEDIR}>")
target_link_libraries(KPublicTransportContribute
    PUBLIC
        KPublicTransport
    PRIVATE
        Qt::Network
)

ecm_generate_headers(KPublicTransportOnboard_FORWARDING_HEADERS
    HEADER_NAMES
        Contributor
    PREFIX KPublicTransport
    REQUIRED_HEADERS KPublicTransportContribute_HEADERS
)
install(TARGETS KPublicTransportContribute EXPORT KPublicTransportTargets ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
ecm_qt_install_logging_categories(
    EXPORT KPUBLICTRANSPORTCONTRIBUTE
    FILE org_kde_kpublictransport_contribute.categories
    DESTINATION ${KDE_INSTALL_LOGGINGCATEGORIESDIR}
)
install(FILES
    ${KPublicTransportContribute_FORWARDING_HEADERS}
    DESTINATION ${KPUBLICTRANSPORT_INSTALL_INCLUDEDIR}/KPublicTransport
)
install(FILES
    ${KPublicTransportContribute_HEADERS}
    ${CMAKE_CURRENT_BINARY_DIR}/kpublictransportcontribute_export.h
    DESTINATION ${KPUBLICTRANSPORT_INSTALL_INCLUDEDIR}/kpublictransport
)
if (KDE_INSTALL_QTMETATYPESDIR) # since 6.27
    install(FILES ${METATYPES_FILE} DESTINATION ${KDE_INSTALL_QTMETATYPESDIR})
endif()
