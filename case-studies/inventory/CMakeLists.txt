# oldest CMake that the course supports
cmake_minimum_required(VERSION 3.16)
project(inventory LANGUAGES CXX)

# C++17 without the extensions of one compiler
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# settings of every target of the course
include(${CMAKE_CURRENT_SOURCE_DIR}/../../tools/course_settings.cmake)

# the items, their text format and the commands
add_library(${PROJECT_NAME}_lib
    include/Settings.h
    include/Inventory.h src/Inventory.cpp
    include/Storage.h src/Storage.cpp
    include/Command.h src/Command.cpp
)
target_link_libraries(${PROJECT_NAME}_lib PRIVATE
    course_settings
)

# the command-line tool
add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROJECT_NAME}_lib
    course_settings
)

# tests, run by ctest
enable_testing()
include(${CMAKE_CURRENT_SOURCE_DIR}/../../dep/Catch2.cmake)
add_executable(${PROJECT_NAME}_test
    tests/test_main.cpp
    tests/test_Inventory.cpp
    tests/test_Storage.cpp
    tests/test_Command.cpp
)
target_link_libraries(${PROJECT_NAME}_test PRIVATE
    ${PROJECT_NAME}_lib
    Catch2::Catch2
    course_settings
)
add_test(NAME ${PROJECT_NAME}_test COMMAND ${PROJECT_NAME}_test)
