# Modern C++ Programming: Beginner's Guide

This repository has the code of the course Modern C++ Programming: Beginner's Guide. It goes from a first program to
functions, tests, classes, files, memory, inheritance, templates, threads and larger programs, all in C++17. The code
runs on Ubuntu and on Windows. Every lecture has a tag, so you can see the code as it is at the end of that lecture.
You can also use the programs without the videos.

## Get the code

```
git clone --recurse-submodules https://github.com/mustafa-gokce/cpp_programming.git
cd cpp_programming
```

The option `--recurse-submodules` also gets Catch2, the test library. If you cloned without it, type
`git submodule update --init` in the folder `cpp_programming`.

This needs Git. On Ubuntu you install it with `sudo apt install git`, for Windows there is an installer on git-scm.com.
Without Git you can download a ZIP file with the newest state from the page of the repository on GitHub, under the
button "Code". The ZIP file has no tags and no Catch2, so the projects that have tests do not build from it.

## What is where

| Folder | Content |
|---|---|
| `lectures/` | small programs, one folder each, independent of each other |
| `case-studies/` | larger programs that grow over several lectures: a bank, an inventory, a text game engine and a duplicate file finder with a thread pool |
| `dep/` | Catch2, fixed at one version |
| `docs/` | the style of the C++ and the CMake files |
| `tools/` | scripts that build and check everything, and settings that the projects share |

The number in front of a folder in `lectures/` is the lecture in which the program begins: `054_vectors` begins in
lecture 54. Not every lecture adds a folder. `lectures/049_catch` is not a program: it holds Catch2 for the tests that
you build with one `g++` command.

## Run one program

You need a compiler for C++17, for example GCC 9 or newer. On Ubuntu, `sudo apt install g++ gdb cmake make` installs
what this part and the next one use. On Windows, the package WinLibs from winlibs.com brings GCC, gdb, CMake and Ninja:
unpack it and add its folder `bin` to the Path. Lectures 3 and 4 show the installation on Ubuntu and on Windows.

The first program stands in `lectures/005_first_program`. Start in the top folder of the copy:

```
cd lectures/005_first_program
g++ -std=c++17 main.cpp -o main
./main
```

It prints:

```
Hello, world!
```

On Windows add `-static` at the end of the `g++` command. Type `cd ../..` to get back to the top folder.

## Build with CMake and run the tests

Every folder in `lectures/` and `case-studies/`, except `lectures/049_catch`, is a complete CMake project. You need
CMake 3.16 or newer. A project with tests runs them with `ctest`:

```
cd lectures/077_structs
cmake -S . -B build
cmake --build build
./build/song
cd build
ctest --output-on-failure
```

The program prints a list of songs. The output of `ctest` says that 100% of the tests passed. The first build takes a
while, because it builds Catch2 too. On Windows the program is `build\song.exe`.

Type `cd ../../..` to get back to the top folder.

The `README.md` of a folder lists its commands and the name of its program. Some folders also have a program or a file
that is wrong on purpose, to show a mistake. Its `README.md` says so.

## See the code of a lecture

The tag of a lecture is `L` and its number with three digits, for example `L009` for lecture 9. In the top folder:

```
git checkout L009
git diff L008 L009
git checkout main
```

The first command shows the files as they are at the end of lecture 9. Git then says that you are in a "detached HEAD"
state, which is normal when you look at a tag. The second command shows what lecture 9 changed; press `q` to leave a
long output. The third command brings you back to the newest state.

## Build and check everything

You only need this when you want to check the whole repository. These commands are for Ubuntu, they need Python 3, Git
and CMake. Type them in the top folder. If you built projects as shown above, delete their `build` folders inside
`lectures/` and `case-studies/` first, because the checks would read the files that CMake made there.

Build every project with strict warnings as errors and run its tests. This takes several minutes:

```
python3 tools/build.py
```

The option `--compiler` takes another compiler, for example `python3 tools/build.py --compiler clang` after
`sudo apt install clang`.

Check the style of the C++ and CMake files. This needs `clang-format-18` and `clang-tidy-18`:

```
python3 tools/check_style.py
```

`python3 tools/check_style.py --fix` repairs the layout. The rules stand in `docs/STYLE-CPP.md` and
`docs/STYLE-CMAKE.md`.

Look for mistakes that the compiler does not see. This needs cppcheck 2.22. The second command builds it in the folder
`.local` of your home folder, the third one runs the check:

```
sudo apt install g++ cmake git
bash tools/install_cppcheck.sh
CPPCHECK="$HOME/.local/cppcheck-2.22.0/bin/cppcheck" python3 tools/run_cppcheck.py
```

The workflow of the repository builds and tests the programs on Ubuntu with GCC, Clang and the sanitizers, and on
Windows with the GCC of WinLibs. With MinGW on Ubuntu it only builds them. It also checks the style and runs cppcheck.
The Actions page of the repository on GitHub shows the results.

## License

0BSD, see [LICENSE](LICENSE). You may use the code for everything, also in commercial programs, without naming the
source. The files `catch_amalgamated.hpp` and `catch_amalgamated.cpp` in a folder are Catch2, under the licence in the
`LICENSE.txt` next to them.
