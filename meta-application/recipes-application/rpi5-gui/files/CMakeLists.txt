cmake_minimum_required(VERSION 3.16)

project(rpi5-gui VERSION 1.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Network)

qt_standard_project_setup()

qt_add_executable(rpi5-gui
    main.cpp
    dashboardupdater.h
    dashboardupdater.cpp
)

qt_add_resources(rpi5-gui "qml_resources"
    PREFIX "/"
    FILES
        Main.qml
)

target_link_libraries(rpi5-gui
    PRIVATE Qt6::Quick Qt6::Network
)

install(TARGETS rpi5-gui
    RUNTIME DESTINATION bin
)
