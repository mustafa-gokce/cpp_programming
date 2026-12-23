# oldest CMake that we support
cmake_minimum_required(VERSION 3.16)
project(square LANGUAGES CXX)

# C++17, no compiler extensions
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# program of the example
add_executable(${PROJECT_NAME}
    main.cpp
    include/Limits.h
    include/Square.h src/Square.cpp
)
