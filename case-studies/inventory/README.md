# Inventory

A library that keeps the items of a workshop and adds and takes pieces. So far there is no
program, only the tests.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/inventory_test -r compact --rng-seed 1

On Windows the program is `build\inventory_test.exe`.

## Output

The program shows every test, its last line is:

    All tests passed (26 assertions in 7 test cases)
