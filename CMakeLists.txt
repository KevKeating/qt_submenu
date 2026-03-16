cmake_minimum_required(VERSION 3.24)
project(qt_submenu LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(qt_submenu main.cpp)

target_link_libraries(qt_submenu PRIVATE Qt6::Widgets)

if(EMSCRIPTEN)
    target_link_options(qt_submenu PRIVATE -lembind -sASYNCIFY)
endif()
