# Real Qt Quick proof, opt-in only. This does not replace the Qt Widgets target.
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2 QuickDialogs2 Test)
qt_add_executable(rental_studio_qtquick_spike main.cpp
    fleet_presentation.h
    launch_options.h launch_options.cpp
    portfolio_walkthrough.h portfolio_walkthrough.cpp
    process_test_harness.h process_test_harness.cpp
    native_smoke.h native_preflight_tests.cpp native_ui_smoke.cpp
    reject_write_storage.h
    workspace_bindings.h workspace_bindings.cpp
    runtime_probe.h runtime_probe.cpp
    p5_synthetic_session.h p5_synthetic_session.cpp
    motion_policy.h motion_policy.cpp
    fleet_add_controller.h fleet_add_controller.cpp
    fleet_photo_store.h fleet_photo_store.cpp
    fleet_remove_controller.h fleet_remove_controller.cpp
    p6_archived_delete_controller.h p6_archived_delete_controller.cpp
    ${PROJECT_SOURCE_DIR}/src/application/fleet_read_service.cpp
    ${PROJECT_SOURCE_DIR}/src/application/rental_read_service.cpp
    ${PROJECT_SOURCE_DIR}/src/application/rental_list_model.h
    ${PROJECT_SOURCE_DIR}/src/application/rental_list_model.cpp
    ${PROJECT_SOURCE_DIR}/src/application/rental_quote_service.cpp
    ${PROJECT_SOURCE_DIR}/src/application/rental_confirm_service.cpp
    ${PROJECT_SOURCE_DIR}/src/application/rental_return_controller.h
    ${PROJECT_SOURCE_DIR}/src/application/rental_return_controller.cpp
    ${PROJECT_SOURCE_DIR}/src/application/rental_booking_controller.h
    ${PROJECT_SOURCE_DIR}/src/application/rental_booking_controller.cpp
    ${PROJECT_SOURCE_DIR}/src/application/rental_archive_controller.h
    ${PROJECT_SOURCE_DIR}/src/application/rental_archive_controller.cpp
    ${PROJECT_SOURCE_DIR}/src/application/rental_admin_commands.cpp)
target_link_libraries(rental_studio_qtquick_spike
    PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2 Qt6::QuickDialogs2 Qt6::Test)
if(WIN32)
    target_link_libraries(rental_studio_qtquick_spike PRIVATE user32)
endif()
# Reuse existing rights-audited, illustrative repo JPEGs in the new
# *fictional* Fleet gallery. They are candidates, not final model/year photos.
# Honda/Yamaha retain a neutral silhouette pending source/owner approval.
qt_add_resources(rental_studio_qtquick_spike "fleet_demo_photo_candidates"
    PREFIX "/fleet-demo-photos"
    BASE "${PROJECT_SOURCE_DIR}/assets"
    FILES
        "${PROJECT_SOURCE_DIR}/assets/toyota_corolla.jpg"
        "${PROJECT_SOURCE_DIR}/assets/ford_ranger.jpg"
        "${PROJECT_SOURCE_DIR}/assets/hyundai_i20.jpg")
# R2 deliberate Inter-vs-system typography trial (OFF in normal offline builds).
# CI opts in to fetch verified pinned official bytes and bundle the TTF locally.
option(BUILD_R2_INTER_FONT_TRIAL "Embed an opt-in source-verified Inter variable font for Qt screenshot comparison" OFF)
if(BUILD_R2_INTER_FONT_TRIAL)
    find_package(Python3 COMPONENTS Interpreter REQUIRED)
    set(R2_INTER_BUILD_DIR "${CMAKE_CURRENT_BINARY_DIR}/r2_inter_font")
    set(R2_INTER_FILE "${R2_INTER_BUILD_DIR}/InterVariable.ttf")
    execute_process(
        COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/fetch_r2_inter_trial.py"
                --output "${R2_INTER_FILE}"
        RESULT_VARIABLE R2_INTER_FETCH_RESULT
        OUTPUT_VARIABLE R2_INTER_FETCH_OUT
        ERROR_VARIABLE R2_INTER_FETCH_ERR
    )
    if(NOT R2_INTER_FETCH_RESULT EQUAL 0 OR NOT EXISTS "${R2_INTER_FILE}")
        message(FATAL_ERROR "Inter pilot font source verification failed: ${R2_INTER_FETCH_OUT} ${R2_INTER_FETCH_ERR}")
    endif()
    message(STATUS "${R2_INTER_FETCH_OUT}")
    qt_add_resources(rental_studio_qtquick_spike "r2_inter_font_trial"
        PREFIX "/r2-fonts"
        BASE "${R2_INTER_BUILD_DIR}"
        FILES "${R2_INTER_FILE}")
    qt_add_resources(rental_studio_qtquick_spike "r2_inter_font_license"
        PREFIX "/r2-font-notices"
        BASE "${CMAKE_CURRENT_SOURCE_DIR}/assets/r2_fonts"
        FILES "${CMAKE_CURRENT_SOURCE_DIR}/assets/r2_fonts/INTER_OFL.txt")
    target_compile_definitions(rental_studio_qtquick_spike PRIVATE RENTAL_STUDIO_R2_INTER_TRIAL=1)
endif()
# R2 licensed, offline local SVG icon resources.
set(R2_ICON_NAMES layout-grid car-front clipboard-list plus layers key-round database circle-check chevron-right x)
set(R2_ICON_ASSETS)
foreach(R2_TONE inverse active emerald)
    foreach(R2_NAME IN LISTS R2_ICON_NAMES)
        list(APPEND R2_ICON_ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/assets/r2_icons/${R2_TONE}/${R2_NAME}.svg")
    endforeach()
endforeach()
qt_add_resources(rental_studio_qtquick_spike "r2_lucide_icons"
    PREFIX "/r2-icons"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/assets/r2_icons"
    FILES ${R2_ICON_ASSETS} "${CMAKE_CURRENT_SOURCE_DIR}/assets/r2_icons/LICENSE-LUCIDE.txt")
find_package(Qt6 6.5 COMPONENTS Svg QUIET)
if(TARGET Qt6::Svg)
    target_link_libraries(rental_studio_qtquick_spike PRIVATE Qt6::Svg)
endif()
# R0 portfolio: embedded fingerprint-guarded demo and optional local CC0 photos.
qt_add_resources(rental_studio_qtquick_spike "portfolio_seed"
    PREFIX "/portfolio-demo"
    BASE "${PROJECT_SOURCE_DIR}/portfolio"
    FILES
        "${PROJECT_SOURCE_DIR}/portfolio/vehicles.txt"
        "${PROJECT_SOURCE_DIR}/portfolio/photo_map.tsv")
file(GLOB PORTFOLIO_CC0_IMAGES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/assets/portfolio/*.jpg")
if(PORTFOLIO_CC0_IMAGES)
    qt_add_resources(rental_studio_qtquick_spike "portfolio_cc0_images"
        PREFIX "/portfolio-photos"
        BASE "${PROJECT_SOURCE_DIR}/assets/portfolio"
        FILES ${PORTFOLIO_CC0_IMAGES})
endif()
# Only intentionally model-matched candidate files enter the QA executable.
# Attribution and per-file licences are shipped with the Windows review ZIP.
file(STRINGS "${PROJECT_SOURCE_DIR}/catalogue_acquisition/model_photo_map.tsv"
    CURATED_PHOTO_MAP_LINES)
set(CURATED_PHOTO_FILES)
foreach(CURATED_PHOTO_MAP_LINE IN LISTS CURATED_PHOTO_MAP_LINES)
    string(REPLACE "|" ";" CURATED_PHOTO_FIELDS "${CURATED_PHOTO_MAP_LINE}")
    list(LENGTH CURATED_PHOTO_FIELDS CURATED_PHOTO_FIELDS_COUNT)
    if(NOT CURATED_PHOTO_FIELDS_COUNT EQUAL 3)
        message(FATAL_ERROR "Invalid curated model image map row")
    endif()
    list(GET CURATED_PHOTO_FIELDS 2 CURATED_PHOTO_RELATIVE)
    if(NOT CURATED_PHOTO_RELATIVE MATCHES "^batch0[1-5]/images/[a-z0-9_]+$")
        message(FATAL_ERROR "Unsafe model image path")
    endif()
    set(CURATED_PHOTO_SOURCE "${PROJECT_SOURCE_DIR}/catalogue_acquisition/${CURATED_PHOTO_RELATIVE}.jpg")
    if(NOT EXISTS "${CURATED_PHOTO_SOURCE}")
        message(FATAL_ERROR "Curated model reference image missing")
    endif()
    list(APPEND CURATED_PHOTO_FILES "${CURATED_PHOTO_SOURCE}")
endforeach()
qt_add_resources(rental_studio_qtquick_spike "curated_model_family_photos"
    PREFIX "/catalogue-photos"
    BASE "${PROJECT_SOURCE_DIR}/catalogue_acquisition"
    FILES
        "${PROJECT_SOURCE_DIR}/catalogue_acquisition/model_photo_map.tsv"
        ${CURATED_PHOTO_FILES})
# Exact existing author/source/licence metadata, bundled for offline display.
qt_add_resources(rental_studio_qtquick_spike "curated_photo_credit_metadata"
    PREFIX "/fleet-credit-data"
    BASE "${PROJECT_SOURCE_DIR}/catalogue_acquisition"
    FILES
        "${PROJECT_SOURCE_DIR}/catalogue_acquisition/batch01/source_manifest.json"
        "${PROJECT_SOURCE_DIR}/catalogue_acquisition/batch02/source_manifest.json"
        "${PROJECT_SOURCE_DIR}/catalogue_acquisition/batch03/source_manifest.json"
        "${PROJECT_SOURCE_DIR}/catalogue_acquisition/batch04/source_manifest.json"
        "${PROJECT_SOURCE_DIR}/catalogue_acquisition/batch05/source_manifest.json")
qt_add_resources(rental_studio_qtquick_spike "portfolio_photo_credit_metadata"
    PREFIX "/portfolio-credit-data"
    BASE "${PROJECT_SOURCE_DIR}/assets/portfolio"
    FILES "${PROJECT_SOURCE_DIR}/assets/portfolio/source_manifest.json")
# Explicit fictional-only integration into this REAL Qt Quick executable.
# NOT the default workspace, not commercial storage and not a Widgets change.
if(BUILD_P7_SQLITE_SANDBOX)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Sql)
    target_link_libraries(rental_studio_qtquick_spike PRIVATE Qt6::Sql)
    target_compile_definitions(rental_studio_qtquick_spike PRIVATE RENTAL_STUDIO_P7_SQL_LAB=1)
    target_sources(rental_studio_qtquick_spike PRIVATE
        ${PROJECT_SOURCE_DIR}/src/application/p7_sandbox/sqlite_repository.h
        ${PROJECT_SOURCE_DIR}/src/application/p7_sandbox/sqlite_read_projection.h
        ${PROJECT_SOURCE_DIR}/src/application/p7_sandbox/fictional_fleet_snapshot.h
        ${PROJECT_SOURCE_DIR}/src/application/p7_sandbox/fictional_operations_snapshot.h
        ${PROJECT_SOURCE_DIR}/src/application/p7_sandbox/repository_preview_controller.h)
endif()
# Compile the SHA-256 of the exact fictional fixtures into the executable.
# Neither a portable kit nor Qt Creator may ingest arbitrary operational records.
file(SHA256 "${PROJECT_SOURCE_DIR}/demo/vehicles.txt" P2_VEHICLES_SHA256)
file(SHA256 "${PROJECT_SOURCE_DIR}/demo/rentals.txt" P2_RENTALS_SHA256)
file(SHA256 "${PROJECT_SOURCE_DIR}/portfolio/vehicles.txt" PORTFOLIO_VEHICLES_SHA256)
target_compile_definitions(rental_studio_qtquick_spike PRIVATE
    RENTAL_STUDIO_DEMO_DIR="${PROJECT_SOURCE_DIR}/demo"
    RENTAL_STUDIO_DEMO_VEHICLES_SHA256="${P2_VEHICLES_SHA256}"
    RENTAL_STUDIO_DEMO_RENTALS_SHA256="${P2_RENTALS_SHA256}"
    RENTAL_STUDIO_PORTFOLIO_VEHICLES_SHA256="${PORTFOLIO_VEHICLES_SHA256}")
target_include_directories(rental_studio_qtquick_spike PRIVATE "${PROJECT_SOURCE_DIR}")
target_sources(rental_studio_qtquick_spike PRIVATE
    "${PROJECT_SOURCE_DIR}/vehicle.cpp"
    "${PROJECT_SOURCE_DIR}/car.cpp"
    "${PROJECT_SOURCE_DIR}/motorcycle.cpp"
    "${PROJECT_SOURCE_DIR}/rental.cpp"
    "${PROJECT_SOURCE_DIR}/rentalsystem.cpp")
# Opt in to the standard qrc:/qt/qml prefix for engine.loadFromModule.
qt_policy(SET QTP0001 NEW)
qt_add_qml_module(rental_studio_qtquick_spike
    URI RentalStudioSpike
    VERSION 1.0
    QML_FILES Main.qml WorkspaceSidebar.qml WorkspaceHeader.qml DesignTokens.qml PrecisionPrimaryButton.qml OverviewAvailabilityPanel.qml FleetStatusPill.qml FocusFrame.qml DangerButton.qml VehicleSilhouette.qml WorkspaceNavButton.qml SidebarGlyph.qml R2LucideIcon.qml FleetAddDialog.qml FleetRemoveDialog.qml P6ArchivedDeleteDialog.qml
              AccessibleTextField.qml DomainMessage.qml RentalStatusLabel.qml
              ConfirmActionDialog.qml OverviewMetricCard.qml EditorialVehiclePreview.qml P7FictionalSqlLab.qml P7LabSnapshotCard.qml)
include("${CMAKE_CURRENT_SOURCE_DIR}/NativeTests.cmake")
