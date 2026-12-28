# oldest CMake that the course supports
cmake_minimum_required(VERSION 3.16)
project(history LANGUAGES CXX)

# C++17 without the extensions of one compiler
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# settings of every target of the course
include(${CMAKE_CURRENT_SOURCE_DIR}/../../tools/course_settings.cmake)

# program that changes two values and undoes the changes
add_executable(${PROJECT_NAME}
    include/History.h
    main.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    course_settings
)

# tests, run by ctest
enable_testing()
include(${CMAKE_CURRENT_SOURCE_DIR}/../../dep/Catch2.cmake)
add_executable(${PROJECT_NAME}_test
    tests/test_History.cpp
)
target_link_libraries(${PROJECT_NAME}_test PRIVATE
    Catch2::Catch2WithMain
    course_settings
)
add_test(NAME ${PROJECT_NAME}_test COMMAND ${PROJECT_NAME}_test)
