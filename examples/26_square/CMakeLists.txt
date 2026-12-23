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

# program of the example
add_executable(${PROJECT_NAME}
    main.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROJECT_NAME}_lib
)
