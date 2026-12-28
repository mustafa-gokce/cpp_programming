# My project

A form for your own programs: one class, its tests and one program. The folder `catch` holds
Catch2, so the project builds in any place.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/my_project
    cd build && ctest --output-on-failure

On Windows the program is `build\my_project.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    Minutes practised: 25
    Minutes left: 35
