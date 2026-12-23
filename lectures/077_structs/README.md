# Structures

A `struct` keeps the title and the length of a song together, and the program prints two songs.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/song
    cd build && ctest --output-on-failure

On Windows the program is `build\song.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    Morning Rain, 1:05
    Long Road, 3:20
