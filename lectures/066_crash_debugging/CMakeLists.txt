# oldest CMake that the course supports
cmake_minimum_required(VERSION 3.16)
project(crash LANGUAGES CXX)

# C++17 without the extensions of one compiler
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# settings of every target of the course
include(${CMAKE_CURRENT_SOURCE_DIR}/../../tools/course_settings.cmake)

# program of the example
add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE
    course_settings
)

# program that divides by zero when the input is 0
add_executable(${PROJECT_NAME}_divide divide.cpp)
target_link_libraries(${PROJECT_NAME}_divide PRIVATE
    course_settings
)
