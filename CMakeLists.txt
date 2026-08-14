cmake_minimum_required(VERSION 3.16)

project(EngineerNotebook
    VERSION 0.1
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(EngineerNotebook
    src/main.cpp

    src/MainWindow.cpp
    src/MainWindow.h

    src/Canvas/BlueprintCanvas.cpp
    src/Canvas/BlueprintCanvas.h
)

target_link_libraries(EngineerNotebook
    PRIVATE
        Qt6::Widgets
)