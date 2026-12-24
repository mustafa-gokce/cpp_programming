# Inventory

A library that keeps the items of a workshop, adds and takes pieces and lists what is below its
minimum. So far there is no program, only the tests.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/inventory_test -r compact --rng-seed 1

On Windows the program is `build\inventory_test.exe`.

## Output

The program shows every test, its last line is:

    All tests passed (43 assertions in 10 test cases)
