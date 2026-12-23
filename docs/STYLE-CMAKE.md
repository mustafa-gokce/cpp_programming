# CMake style

How the CMake files of this course are written. They work with CMake 3.16 and newer. `python3 tools/check_style.py` checks the rules that
are marked **(tool)** and prints file, line and rule. It finds the usual mistakes, not every one, so the files are read too. `--fix` repairs the layout.

A lecture sometimes has to show what a rule forbids. Then `style-exceptions.txt` names the file or folder, the rule and the reason.

## 1. Layout

- M-101 **(tool)** Four spaces for each level. Commands are in lower case. `if (`, `elseif (`, `foreach (` and `while (` have a blank before
  the bracket, all other commands do not. `else()` and `endif()` are empty. There is never more than one blank line, and no blank at the end
  of a line.
- M-102 **(tool)** Lines end with LF, and the last line ends too.
- M-103 **(tool)** Every block starts with one comment line. It starts in lower case, has no full stop and says what the block does. A block is
  what stands after a blank line.
- M-104 A list of files or libraries has one item on each line. The closing `)` stands alone on the last line.

## 2. Start of a project

- M-201 **(tool)** The first command is `cmake_minimum_required(VERSION 3.16)`, then comes `project()`.
- M-202 **(tool)** The project has the name of its folder, without the number: `project(counter LANGUAGES CXX)` in `01_counter`.
- M-203 **(tool)** The language is set with three lines: `CMAKE_CXX_STANDARD 17`, `CMAKE_CXX_STANDARD_REQUIRED ON` and `CMAKE_CXX_EXTENSIONS OFF`.
- M-204 **(tool)** The build type and the optimizer flags come from the command line, never from the file.
- M-205 **(tool)** Warning flags come from `tools/strict_warnings.cmake`. A learner with another compiler can still build the project.
- M-206 **(tool)** An option starts with the name of its project: `option(COUNTER_BUILD_TESTS "Build the tests" ON)`.

## 3. Targets

- M-301 **(tool)** The name of a target starts with `${PROJECT_NAME}`: `${PROJECT_NAME}_lib`, `${PROJECT_NAME}_test`. The main program is
  `${PROJECT_NAME}`.
- M-302 **(tool)** Settings belong to a target. Commands for a whole folder are not used: `include_directories`, `link_libraries`,
  `link_directories`, `add_definitions`, `add_compile_options`, `add_compile_definitions`, `add_link_options`.
- M-303 **(tool)** `target_link_libraries` has a keyword and one library on each line. The keyword is `PRIVATE`, or `INTERFACE` for a target
  without files.
- M-304 **(tool)** The files stand in the target. No `file(GLOB)` and no variable for the list.
- M-305 **(tool)** The type of a library is not written, so that `BUILD_SHARED_LIBS` can choose it. `INTERFACE` and `ALIAS` are allowed.
- M-306 A header and its source stand on one line: `include/Counter.h src/Counter.cpp`.
- M-307 Own headers are found by their relative path, so a target needs no `target_include_directories` for them.
- M-308 Blocks that repeat become a function with a comment that says what it does.
- M-309 Every target of a project is linked to `course_settings` of `tools/course_settings.cmake`, `PRIVATE`, or `INTERFACE`
  for a target without files. It defines `_GLIBCXX_ASSERTIONS` in every build but the ones for release, and links programs
  of MinGW with `-static`. A project writes neither of the two itself.

```cmake
# settings of every target of the course
include(${CMAKE_CURRENT_SOURCE_DIR}/../../tools/course_settings.cmake)

# library with the code that the program and the tests share
add_library(${PROJECT_NAME}_lib
    include/Counter.h src/Counter.cpp
)
target_link_libraries(${PROJECT_NAME}_lib PRIVATE
    course_settings
)

# program of the example
add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROJECT_NAME}_lib
    course_settings
)
```

## 4. Dependencies and tests

- M-401 **(tool)** Dependencies are Git submodules in `dep/` with a fixed version. Nothing is downloaded while CMake runs, so there is no
  `FetchContent` and no `ExternalProject`. A dependency is never changed.
- M-402 **(tool)** Catch2 comes from `include(${CMAKE_CURRENT_SOURCE_DIR}/../../dep/Catch2.cmake)`.
- M-403 **(tool)** One test program for each project with every file of `tests/`, and one `add_test` for it. No `catch_discover_tests`.
- M-404 `enable_testing()` stands in the `CMakeLists.txt` of the project, before `add_test`.

```cmake
# tests
enable_testing()
include(${CMAKE_CURRENT_SOURCE_DIR}/../../dep/Catch2.cmake)
add_executable(${PROJECT_NAME}_test
    tests/test_Counter.cpp
)
target_link_libraries(${PROJECT_NAME}_test PRIVATE
    ${PROJECT_NAME}_lib
    Catch2::Catch2WithMain
    course_settings
)
add_test(NAME ${PROJECT_NAME}_test COMMAND ${PROJECT_NAME}_test)
```

## 5. Messages

- M-501 An error message says what is wrong and what to do: `message(FATAL_ERROR "Catch2 is missing, get it with: git submodule update --init")`.
- M-502 A message has no full stop at the end.
