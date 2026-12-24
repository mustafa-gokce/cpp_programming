# Splitting lines

Functions that split a line at a separator and turn a text into a number. The folder has no
program of its own, only the tests.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/fields_test -r compact --rng-seed 1

On Windows the program is `build\fields_test.exe`.

## Output

    RNG seed: 1
    All tests passed (10 assertions in 6 test cases)
