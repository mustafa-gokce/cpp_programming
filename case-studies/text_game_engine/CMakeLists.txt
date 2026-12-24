# oldest CMake that the course supports
cmake_minimum_required(VERSION 3.16)
project(text_game LANGUAGES CXX)

# C++17 without the extensions of one compiler
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# settings of every target of the course
include(${CMAKE_CURRENT_SOURCE_DIR}/../../tools/course_settings.cmake)

# the engine of the game
add_library(${PROJECT_NAME}_lib
    include/Command.h src/Command.cpp
    include/Room.h src/Room.cpp
    include/GenericCharacter.h src/GenericCharacter.cpp
    include/Guard.h src/Guard.cpp
    include/Merchant.h src/Merchant.cpp
    include/World.h src/World.cpp
    include/Game.h src/Game.cpp
)
target_link_libraries(${PROJECT_NAME}_lib PRIVATE
    course_settings
)

# the program that plays a world file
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
    tests/test_Command.cpp
    tests/test_Room.cpp
    tests/test_GenericCharacter.cpp
    tests/test_World.cpp
    tests/test_Game.cpp
)
target_link_libraries(${PROJECT_NAME}_test PRIVATE
    ${PROJECT_NAME}_lib
    Catch2::Catch2
    course_settings
)
add_test(NAME ${PROJECT_NAME}_test COMMAND ${PROJECT_NAME}_test)
