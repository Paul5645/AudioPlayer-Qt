cmake_minimum_required(VERSION 3.16)
project(AudioPlayer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia Svg)

set(PROJECT_SOURCES
    src/main.cpp
    src/MainWindow.h
    src/MainWindow.cpp
    src/PlayerController.h
    src/PlayerController.cpp
    src/PlaylistManager.h
    src/PlaylistManager.cpp
    src/AudioService.h
    src/AudioService.cpp
    src/FileScanner.h
    src/FileScanner.cpp
    resources.qrc
)

if(WIN32)
    list(APPEND PROJECT_SOURCES app.rc)
endif()

qt_add_executable(AudioPlayer ${PROJECT_SOURCES})

target_link_libraries(AudioPlayer PRIVATE
    Qt6::Widgets
    Qt6::Multimedia
    Qt6::Svg
)

target_include_directories(AudioPlayer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
