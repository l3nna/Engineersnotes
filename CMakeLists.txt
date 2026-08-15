cmake_minimum_required(VERSION 3.16)

project(EngineerNotebook VERSION 0.5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_PREFIX_PATH "D:/Qt/6.11.1/mingw_64")
set(Qt6_DIR "D:/Qt/6.11.1/mingw_64/lib/cmake/Qt6")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(EngineerNotebook
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h

    src/Canvas/BlueprintCanvas.cpp
    src/Canvas/BlueprintCanvas.h

    src/Canvas/TextEditor.cpp
    src/Canvas/TextEditor.h
)

target_include_directories(EngineerNotebook PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(EngineerNotebook PRIVATE
    Qt6::Widgets
)


