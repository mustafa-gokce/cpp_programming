# oldest CMake that we support
cmake_minimum_required(VERSION 3.16)
project(square LANGUAGES CXX)

# C++17, no compiler extensions
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# code for the program and the test
add_library(${PROJECT_NAME}_lib
    include/Limits.h
    include/Square.h src/Square.cpp
)

# warnings, also for who links it
target_compile_options(
    ${PROJECT_NAME}_lib PUBLIC
    -Wall -Wextra -Werror=return-type
)

# checks of the standard library
target_compile_definitions(
    ${PROJECT_NAME}_lib PUBLIC
    _GLIBCXX_ASSERTIONS
)

# MinGW: the program runs anywhere
if (MINGW)
    target_link_options(
        ${PROJECT_NAME}_lib PUBLIC
        -static
    )
endif()

# program of the example
add_executable(${PROJECT_NAME}
    main.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROJECT_NAME}_lib
)

# test program, run by ctest
enable_testing()
include(${CMAKE_CURRENT_SOURCE_DIR}/../../dep/Catch2.cmake)
add_executable(${PROJECT_NAME}_test
    tests/test_Square.cpp
)
target_link_libraries(${PROJECT_NAME}_test PRIVATE
    ${PROJECT_NAME}_lib
    Catch2::Catch2WithMain
)
add_test(NAME ${PROJECT_NAME}_test COMMAND ${PROJECT_NAME}_test)
