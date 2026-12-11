cmake_minimum_required(VERSION 3.16)

project(VehicleRentalSystem_A3 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_AUTOUIC OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    resources/portfolio.qrc
    vehicle.cpp
    vehicle.h
    car.cpp
    car.h
    motorcycle.cpp
    motorcycle.h
    rental.cpp
    rental.h
    rentalsystem.cpp
    rentalsystem.h
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(VehicleRentalSystem_A3
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    add_executable(VehicleRentalSystem_A3
        ${PROJECT_SOURCES}
    )
endif()

target_link_libraries(VehicleRentalSystem_A3
    PRIVATE Qt${QT_VERSION_MAJOR}::Widgets
)

set_target_properties(VehicleRentalSystem_A3 PROPERTIES
    WIN32_EXECUTABLE TRUE
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(VehicleRentalSystem_A3)
endif()

# Tests exercise the domain without opening the GUI. Each test uses QTemporaryDir.
include(CTest)
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/LegacyTests.cmake")

option(BUILD_P7_SQLITE_SANDBOX "Build the optional SQLite Lab and its tests" OFF)

option(BUILD_QTQUICK_P2_SPIKE "Build the Rental Studio Qt Quick application" OFF)
if(BUILD_QTQUICK_P2_SPIKE)
    if(NOT QT_VERSION_MAJOR EQUAL 6)
        message(FATAL_ERROR "Rental Studio Qt Quick requires Qt 6.5 or later.")
    endif()
    add_subdirectory(spikes/qtquick_p2)
endif()

# Build the standalone tests for the SQLite Lab.
if(BUILD_P7_SQLITE_SANDBOX)
    if(NOT QT_VERSION_MAJOR EQUAL 6 OR NOT BUILD_TESTING)
        message(FATAL_ERROR "P7 sandbox requires Qt6 and BUILD_TESTING=ON")
    endif()
    add_subdirectory(tests/p7_sandbox)
endif()
