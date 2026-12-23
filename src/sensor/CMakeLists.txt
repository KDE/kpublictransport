# SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

add_library(KPublicTransportSensor)
qt_extract_metatypes(KPublicTransportSensor OUTPUT_FILES METATYPES_FILE)
get_filename_component(METATYPES_FILE_NAME ${METATYPES_FILE} NAME)
target_sources(KPublicTransportSensor INTERFACE $<INSTALL_INTERFACE:${KDE_INSTALL_QTMETATYPESDIR}/${METATYPES_FILE_NAME}>)

target_sources(KPublicTransportSensor PRIVATE
    abstractbackend.cpp
    contributor.cpp
    transitousbackend.cpp
)

ecm_qt_declare_logging_category(KPublicTransportSensor
    HEADER logging.h
    IDENTIFIER KPublicTransport::Log
    CATEGORY_NAME org.kde.kpublictransport.sensor
    DESCRIPTION "KPublicTransport crowd-sourcing"
    EXPORT KPUBLICTRANSPORTSENSOR
)

generate_export_header(KPublicTransportSensor BASE_NAME KPublicTransportSensor)
set_target_properties(KPublicTransportSensor PROPERTIES
    VERSION ${KPUBLICTRANSPORT_VERSION}
    SOVERSION ${KPUBLICTRANSPORT_SOVERSION}
)
target_include_directories(KPublicTransportSensor PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>")
target_include_directories(KPublicTransportSensor INTERFACE "$<INSTALL_INTERFACE:${KPUBLICTRANSPORT_INSTALL_INCLUDEDIR}>")
target_link_libraries(KPublicTransportSensor
    PUBLIC
        KPublicTransport
    PRIVATE
        Qt::Network
)

ecm_generate_headers(KPublicTransportOnboard_FORWARDING_HEADERS
    HEADER_NAMES
        Contributor
    PREFIX KPublicTransport
    REQUIRED_HEADERS KPublicTransportSensor_HEADERS
)
install(TARGETS KPublicTransportSensor EXPORT KPublicTransportTargets ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
ecm_qt_install_logging_categories(
    EXPORT KPUBLICTRANSPORTSENSOR
    FILE org_kde_kpublictransport_sensor.categories
    DESTINATION ${KDE_INSTALL_LOGGINGCATEGORIESDIR}
)
install(FILES
    ${KPublicTransportSensor_FORWARDING_HEADERS}
    DESTINATION ${KPUBLICTRANSPORT_INSTALL_INCLUDEDIR}/KPublicTransport
)
install(FILES
    ${KPublicTransportSensor_HEADERS}
    ${CMAKE_CURRENT_BINARY_DIR}/kpublictransportsensor_export.h
    DESTINATION ${KPUBLICTRANSPORT_INSTALL_INCLUDEDIR}/kpublictransport
)
if (KDE_INSTALL_QTMETATYPESDIR) # since 6.27
    install(FILES ${METATYPES_FILE} DESTINATION ${KDE_INSTALL_QTMETATYPESDIR})
endif()
