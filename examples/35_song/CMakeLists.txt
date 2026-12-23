# oldest CMake that we support
cmake_minimum_required(VERSION 3.16)
project(song LANGUAGES CXX)

# C++17, no compiler extensions
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# settings of every target of the course
include(${CMAKE_CURRENT_SOURCE_DIR}/../../tools/course_settings.cmake)

# code for the program and the test
add_library(${PROJECT_NAME}_lib
    include/Song.h src/Song.cpp
)
target_link_libraries(${PROJECT_NAME}_lib PRIVATE
    course_settings
)

# program of the example
add_executable(${PROJECT_NAME}
    main.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROJECT_NAME}_lib
    course_settings
)

# test program, run by ctest
enable_testing()
include(${CMAKE_CURRENT_SOURCE_DIR}/../../dep/Catch2.cmake)
add_executable(${PROJECT_NAME}_test
    tests/test_Song.cpp
)
target_link_libraries(${PROJECT_NAME}_test PRIVATE
    ${PROJECT_NAME}_lib
    Catch2::Catch2WithMain
    course_settings
)
add_test(NAME ${PROJECT_NAME}_test COMMAND ${PROJECT_NAME}_test)
