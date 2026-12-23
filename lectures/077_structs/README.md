# Structures

A `struct` keeps the title and the length of a song together, and the program prints a list of
songs, its whole length and the search for two titles.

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
    Night Train, 2:05
    Total: 390 seconds
    Found: Long Road
    Not found: Blue Sky
