cmake_minimum_required(VERSION 3.16)

# 开启 compile_commands.json 生成
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
project(MusicPlayer)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON) # 自动处理信号槽的元对象编译

# 在 find_package 之前，手动指定 Qt 的安装路径
list(APPEND CMAKE_PREFIX_PATH "D:\\ran\\Industrial-software\\qt\\6.11.1\\msvc2022_64")
find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia)

qt_standard_project_setup()

add_executable(audio_player
    main.cpp
    audioplayer.h
    audioplayer.cpp
    mainwindow.h
    mainwindow.cpp)

target_link_libraries(audio_player Qt6::Widgets Qt6::Multimedia)
