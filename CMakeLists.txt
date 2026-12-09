cmake_minimum_required(VERSION 3.16)
project(inventaris LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(inventaris
    src/main.cpp
    src/data.cpp
    src/berkas.cpp
    src/jendelautama.cpp
    src/jendelautama.h
    include/data.h
    include/berkas.h
)
target_include_directories(inventaris PRIVATE include src)
target_link_libraries(inventaris PRIVATE Qt6::Widgets)