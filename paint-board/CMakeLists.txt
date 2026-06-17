cmake_minimum_required(VERSION 3.16)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
project(PaintBoard)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

list(APPEND CMAKE_PREFIX_PATH "D:\\ran\\Industrial-software\\qt\\6.11.1\\msvc2022_64")
find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

add_executable(paint_board
    main.cpp
    canvas.h
    canvas.cpp
    mainwindow.h
    mainwindow.cpp)

target_link_libraries(paint_board Qt6::Widgets)