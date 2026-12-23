# oldest CMake that the course supports
cmake_minimum_required(VERSION 3.16)
project(square LANGUAGES CXX)

# C++17 without the extensions of one compiler
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# settings of every target of the course
include(${CMAKE_CURRENT_SOURCE_DIR}/../../tools/course_settings.cmake)

# program of the example
add_executable(${PROJECT_NAME}
    main.cpp
    Limits.h
    Square.h Square.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    course_settings
)

# tests of the function, run by ctest
enable_testing()
include(${CMAKE_CURRENT_SOURCE_DIR}/../../dep/Catch2.cmake)
add_executable(${PROJECT_NAME}_test
    test_Square.cpp
    Square.h Square.cpp
)
target_link_libraries(${PROJECT_NAME}_test PRIVATE
    Catch2::Catch2WithMain
    course_settings
)
add_test(NAME ${PROJECT_NAME}_test COMMAND ${PROJECT_NAME}_test)
