# Modern C++ Programming: Beginner's Guide

Learn C++17 from the first program to applications of several files, each one built and tested.

## Get the code

1. Clone with the test library: `git clone --recurse-submodules https://github.com/mustafa-gokce/cpp_programming.git`
2. Without `--recurse-submodules`, get the test library afterwards: `git submodule update --init`
3. Every lecture with code has a tag. `git checkout L005` shows the code as it is at the end of lecture 5, `git checkout main` brings you back.

## What is where

| Folder | Content |
|---|---|
| `lectures/` | small examples, one folder each, independent of each other |
| `case-studies/` | larger programs that grow over several lectures, one folder each |
| `dep/` | Catch2, the test library, fixed at one version |
| `docs/` | the style of the C++ and the CMake files |
| `tools/` | scripts that build and check everything, and the settings of every project |

## Build one example

You need CMake 3.16 or newer and a compiler for C++17: GCC 9 or newer, Clang, or MinGW-w64 on Windows.
Every folder in `case-studies/` and every folder in `lectures/` but `lectures/049_catch` is a complete CMake project:

1. `cmake -S lectures/<name> -B build/<name>`
2. `cmake --build build/<name>`
3. Run its tests: `cd build/<name>` and `ctest --output-on-failure`

On Windows the commands are the same with WinLibs, a MinGW-w64 package that has GCC, CMake and Ninja inside. In PowerShell type `cd` and `ctest` as two lines.

## Build and check everything

1. Build and test every project with strict warnings: `python3 tools/build.py`
2. Choose a compiler: `python3 tools/build.py --compiler clang-18`
3. Check the style: `python3 tools/check_style.py`, and let it repair the layout: `python3 tools/check_style.py --fix`
4. Let cppcheck 2.22 read the last state of the course, it has to find nothing: `python3 tools/run_cppcheck.py`. `bash tools/install_cppcheck.sh` builds this version.

GitHub builds every change with the oldest and the newest GCC, with Clang, with the sanitizers and with MinGW.
On a Windows computer it builds everything with WinLibs and types the commands of the lectures in PowerShell. The Actions page of the repository shows the results.

## License

0BSD, see [LICENSE](LICENSE). You may use the code for everything, also in commercial programs, without naming the source.
The files `catch_amalgamated.hpp` and `catch_amalgamated.cpp` in a folder are Catch2, under the licence in the `LICENSE.txt` next to them.
