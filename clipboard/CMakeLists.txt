cmake_minimum_required(VERSION 3.16)

set(CMAKE_EXPORT_COMPILE_COMMANDS on)
project(clipboard)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

list(APPEND CMAKE_PREFIX_PATH "D:\\ran\\Industrial-software\\qt\\6.11.1\\msvc2022_64")
find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

add_executable(clipboard
    main.cpp
    clipboardmonitor.cpp
    clipboardmonitor.h
    mainwindow.h
    mainwindow.cpp)

target_link_libraries(clipboard PUBLIC Qt6::Widgets)