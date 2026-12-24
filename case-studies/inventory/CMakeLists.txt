# oldest CMake that the course supports
cmake_minimum_required(VERSION 3.16)
project(inventory LANGUAGES CXX)

# C++17 without the extensions of one compiler
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# settings of every target of the course
include(${CMAKE_CURRENT_SOURCE_DIR}/../../tools/course_settings.cmake)

# the items and their quantities
add_library(${PROJECT_NAME}_lib
    include/Settings.h
    include/Inventory.h src/Inventory.cpp
)
target_link_libraries(${PROJECT_NAME}_lib PRIVATE
    course_settings
)
