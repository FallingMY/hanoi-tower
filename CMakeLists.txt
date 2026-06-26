cmake_minimum_required(VERSION 3.16)
project(HanoiTower LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets OpenGL)

file(GLOB_RECURSE SOURCES src/*.cpp)
file(GLOB_RECURSE HEADERS src/*.h)

qt5_add_resources(RESOURCES resources/resources.qrc)

add_executable(hanoi-tower ${SOURCES} ${HEADERS} ${RESOURCES})
target_link_libraries(hanoi-tower Qt5::Widgets Qt5::OpenGL)
target_include_directories(hanoi-tower PRIVATE src)
