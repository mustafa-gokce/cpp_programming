# Bank case study

A small bank: accounts, money in whole cents and commands that you type.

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
    ranking
    Account 1 of Ada: 50.00
    quit
