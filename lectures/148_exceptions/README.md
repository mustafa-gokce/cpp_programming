# Exceptions

The program reads a percentage and catches two exceptions: `std::stoi` throws one for a word, the
constructor of `Percent` throws one for a number outside 0 to 100.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/percent 75
    ./build/percent 120
    ./build/percent abc
    cd build && ctest --output-on-failure

On Windows the program is `build\percent.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    $ ./build/percent 75
    Percentage: 75
    $ ./build/percent 120
    Not possible: the percentage must be from 0 to 100
    $ ./build/percent abc
    Not possible: stoi
