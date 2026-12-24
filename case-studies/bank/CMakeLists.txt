# oldest CMake that the course supports
cmake_minimum_required(VERSION 3.16)
project(bank LANGUAGES CXX)

# C++17 without the extensions of one compiler
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# settings of every target of the course
include(${CMAKE_CURRENT_SOURCE_DIR}/../../tools/course_settings.cmake)

# settings, money, accounts, the bank and its terminal
add_library(${PROJECT_NAME}_lib
    include/Settings.h
    include/Money.h src/Money.cpp
    include/Account.h src/Account.cpp
    include/Bank.h src/Bank.cpp
    include/Terminal.h src/Terminal.cpp
)
target_link_libraries(${PROJECT_NAME}_lib PRIVATE
    course_settings
)

# program of the bank
add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROJECT_NAME}_lib
    course_settings
)

# tests, run by ctest
enable_testing()
include(${CMAKE_CURRENT_SOURCE_DIR}/../../dep/Catch2.cmake)
add_executable(${PROJECT_NAME}_test
    tests/test_Money.cpp
    tests/test_Account.cpp
    tests/test_Bank.cpp
    tests/test_Terminal.cpp
)
target_link_libraries(${PROJECT_NAME}_test PRIVATE
    ${PROJECT_NAME}_lib
    Catch2::Catch2WithMain
    course_settings
)
add_test(NAME ${PROJECT_NAME}_test COMMAND ${PROJECT_NAME}_test)
