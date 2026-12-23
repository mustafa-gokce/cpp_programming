# Vectors as function parameters

Functions take a list of points by const reference, one prints them and one gives their average.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/average
    cd build && ctest --output-on-failure

On Windows the program is `build\average.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    Points: 7 4 9 6
    Average: 6.5
