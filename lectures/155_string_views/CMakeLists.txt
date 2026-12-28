# oldest CMake that the course supports
cmake_minimum_required(VERSION 3.16)
project(string_views LANGUAGES CXX)

# C++17 without the extensions of one compiler
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# settings of every target of the course
include(${CMAKE_CURRENT_SOURCE_DIR}/../../tools/course_settings.cmake)

# the functions that read one line of a settings file
add_library(${PROJECT_NAME}_lib
    include/SettingLine.h src/SettingLine.cpp
)
target_link_libraries(${PROJECT_NAME}_lib PRIVATE
    course_settings
)

# program that prints name and value of each line
add_executable(${PROJECT_NAME}
    main.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROJECT_NAME}_lib
    course_settings
)

# tests, run by ctest
enable_testing()
include(${CMAKE_CURRENT_SOURCE_DIR}/../../dep/Catch2.cmake)
add_executable(${PROJECT_NAME}_test
    tests/test_SettingLine.cpp
)
target_link_libraries(${PROJECT_NAME}_test PRIVATE
    ${PROJECT_NAME}_lib
    Catch2::Catch2WithMain
    course_settings
)
add_test(NAME ${PROJECT_NAME}_test COMMAND ${PROJECT_NAME}_test)
