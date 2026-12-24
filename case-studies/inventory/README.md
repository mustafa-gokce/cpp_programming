# Inventory

A library that keeps the items of a workshop, lists what is below its minimum and writes and
reads one line of text for each item. So far there is no program, only the tests.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/inventory_test -r compact --rng-seed 1

On Windows the program is `build\inventory_test.exe`.

## Output

The program shows every test, its last line is:

    All tests passed (59 assertions in 17 test cases)
