# oldest CMake that the course supports
cmake_minimum_required(VERSION 3.16)
project(thread_pool LANGUAGES CXX)

# C++17 without the extensions of one compiler
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# settings of every target of the course
include(${CMAKE_CURRENT_SOURCE_DIR}/../../tools/course_settings.cmake)

# the thread library of the system
find_package(Threads REQUIRED)

# the finder of files with equal content and the thread pool
add_library(${PROJECT_NAME}_lib
    include/Settings.h
    include/Arguments.h src/Arguments.cpp
    include/ThreadPool.h src/ThreadPool.cpp
    include/FileFinder.h src/FileFinder.cpp
)
target_link_libraries(${PROJECT_NAME}_lib PRIVATE
    Threads::Threads
    course_settings
)

# the command-line tool
add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROJECT_NAME}_lib
    course_settings
)

# a second program that runs tasks on a pool
add_executable(${PROJECT_NAME}_demo demo.cpp)
target_link_libraries(${PROJECT_NAME}_demo PRIVATE
    ${PROJECT_NAME}_lib
    course_settings
)

# writes the files for a measurement of the finder
add_executable(make_files make_files.cpp)
target_link_libraries(make_files PRIVATE
    course_settings
)

# tests, run by ctest
enable_testing()
include(${CMAKE_CURRENT_SOURCE_DIR}/../../dep/Catch2.cmake)
add_executable(${PROJECT_NAME}_test
    tests/test_main.cpp
    tests/test_Arguments.cpp
    tests/test_ThreadPool.cpp
    tests/test_FileFinder.cpp
)
target_link_libraries(${PROJECT_NAME}_test PRIVATE
    ${PROJECT_NAME}_lib
    Catch2::Catch2
    course_settings
)
add_test(NAME ${PROJECT_NAME}_test COMMAND ${PROJECT_NAME}_test)
