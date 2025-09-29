

#qt_add_library(DesignerProjectContent STATIC)
#qt6_add_qml_module(DesignerProjectContent
#    URI "DesignerProjectContent"
#    VERSION 1.0
#    RESOURCE_PREFIX "/qt/qml"
#    QML_FILES
#        "Screen01.ui.qml"
#        "App.qml"
#)

cmake_minimum_required(VERSION 3.21.1)

project(MidiGame LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/cmake" "${CMAKE_CURRENT_BINARY_DIR}/libs/QMidi/CMakeFiles/")

set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(QT_QML_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml)
set(QML_IMPORT_PATH ${QT_QML_OUTPUT_DIRECTORY}
    CACHE STRING "Import paths for Qt Creator's code model"
    FORCE
)

add_subdirectory(libs/rtaudio/)
add_subdirectory(libs/rtmidi/)
add_subdirectory(libs/QMidi/)

find_package(Qt6 6.7 REQUIRED COMPONENTS Core Gui Qml Quick Quick3D Quick3DPhysics)
#find_package(RtAudio REQUIRED)
#set (RtMidi_DIR ${CMAKE_CURRENT_BINARY_DIR}/libs/rtmidi/)
#find_package(RtMidi REQUIRED)

qt_standard_project_setup()


qt_add_executable(${CMAKE_PROJECT_NAME}
    main.cpp
)

message("PROJECT NAME ${CMAKE_PROJECT_NAME}")
if(APPLE)
    set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES MACOSX_BUNDLE TRUE)
endif()

qt_add_resources(${CMAKE_PROJECT_NAME} "configuration"
    PREFIX "/"
    FILES
        qtquickcontrols2.conf)

qt_add_resources(${CMAKE_PROJECT_NAME}
    PREFIX "/"
    FILES
        midi/)


qt_add_qml_module(${CMAKE_PROJECT_NAME}
    URI MidiGame
    VERSION 1.0
    RESOURCE_PREFIX "/qt/qml"
    SOURCES
        Controller.cpp
        Controller.h
        AudioManager.h
        AudioManager.cpp
        MidiManager.h
        MidiManager.cpp
        utils.h
    IMPORTS
        QtQuick3D
    QML_FILES
        qml/App.qml
        qml/BlackNote.qml
        qml/Keyboard.qml
        qml/MidiNote.qml
        qml/WhiteNote.qml
        qml/keyboardScript.js
        qml/midiNotesScript.js
        qml/MidiNotesInstancer.qml
        qml/Game.qml
        qml/KeyExtension.qml
)

if (BUILD_QDS_COMPONENTS)
    include(qmlcomponents OPTIONAL)
endif()

if (LINK_INSIGHT)
    include(insight OPTIONAL)
endif ()

target_link_libraries(MidiGame PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Quick
    Qt${QT_VERSION_MAJOR}::Quick3D
    Qt${QT_VERSION_MAJOR}::Qml
    rtaudio
    rtmidi
    QMidi)

include(GNUInstallDirs)
install(TARGETS ${CMAKE_PROJECT_NAME}
  BUNDLE DESTINATION .
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
