# Bank case study

A program for a small bank, written one step at a time: accounts, money in whole cents and
commands that you type. End the input with Ctrl+D, on Windows with Ctrl+Z and Enter.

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
    open Ada
    Account 1 belongs to Ada
    deposit 1 5000
    Done
    withdraw 1 9000
    Not enough money
