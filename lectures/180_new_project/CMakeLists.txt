# oldest CMake that the project supports
cmake_minimum_required(VERSION 3.16)
project(my_project LANGUAGES CXX)

# C++17 without the extensions of one compiler
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# code for the program and the tests
add_library(${PROJECT_NAME}_lib
    include/PracticeGoal.h src/PracticeGoal.cpp
)

# warnings for all our targets
target_compile_options(${PROJECT_NAME}_lib PUBLIC
    -Wall -Wextra -Werror=return-type
)

# checks of the standard library
target_compile_definitions(${PROJECT_NAME}_lib PUBLIC
    _GLIBCXX_ASSERTIONS
)

# MinGW: the program runs anywhere
if (MINGW)
    target_link_options(${PROJECT_NAME}_lib PUBLIC
        -static
    )
endif()

# program of the project
add_executable(${PROJECT_NAME}
    main.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROJECT_NAME}_lib
)

# test program with Catch2 from the folder catch, run by ctest
enable_testing()
add_executable(${PROJECT_NAME}_test
    tests/test_PracticeGoal.cpp
    catch/catch_amalgamated.cpp
)
target_include_directories(${PROJECT_NAME}_test PRIVATE
    catch
)
target_link_libraries(${PROJECT_NAME}_test PRIVATE
    ${PROJECT_NAME}_lib
)
add_test(NAME ${PROJECT_NAME}_test COMMAND ${PROJECT_NAME}_test)

# some MinGW compilers need the big object format for Catch2
if (MINGW)
    target_compile_options(${PROJECT_NAME}_test PRIVATE
        -Wa,-mbig-obj
    )
endif()
