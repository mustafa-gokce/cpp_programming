# oldest CMake that the course supports
cmake_minimum_required(VERSION 3.16)
project(condition_variables LANGUAGES CXX)

# C++17 without the extensions of one compiler
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# settings of every target of the course
include(${CMAKE_CURRENT_SOURCE_DIR}/../../tools/course_settings.cmake)

# the thread library of the system
find_package(Threads REQUIRED)

# program in which one thread waits for the other
add_executable(${PROJECT_NAME}
    main.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    Threads::Threads
    course_settings
)
