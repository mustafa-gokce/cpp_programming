# oldest CMake that the course supports
cmake_minimum_required(VERSION 3.16)
project(shapes LANGUAGES CXX)

# C++17 without the extensions of one compiler
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# settings of every target of the course
include(${CMAKE_CURRENT_SOURCE_DIR}/../../tools/course_settings.cmake)

# program that creates two shapes and prints their areas
add_executable(${PROJECT_NAME}
    main.cpp
    include/GenericShape.h src/GenericShape.cpp
    include/Rectangle.h src/Rectangle.cpp
    include/Circle.h src/Circle.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    course_settings
)
