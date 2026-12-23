# Bank case study

A program for a small bank, written one step at a time: so far it prints its name, and its
library has money in whole cents, accounts and the bank that keeps them.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/bank
    cd build && ctest --output-on-failure

On Windows the program is `build\bank.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    Simple bank
