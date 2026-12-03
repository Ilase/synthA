cmake_minimum_required(VERSION 4.3)
project(synthA)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Quick
        Multimedia
        REQUIRED)

add_executable(synthA main.cpp
        Voice.cpp
        Voice.h
        SDevice.cpp
        SDevice.h
        Notes.h
)
qt_policy(SET QTP0001 NEW)

qt_add_qml_module(
        synthA
        URI Synth
        VERSION 1.0
        QML_FILES
            Main.qml

)

target_link_libraries(synthA PRIVATE
        Qt::Core
        Qt::Gui
        Qt::Quick
        Qt::Multimedia
)

