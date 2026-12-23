# Header and source files

A function that squares a number is declared in a header, defined in a source file and called
from `main.cpp`. A second header holds the largest number allowed.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/square
    cd build && ctest --output-on-failure

On Windows the program is `build\square.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    5 squared is 25
    The largest number allowed is 46340
