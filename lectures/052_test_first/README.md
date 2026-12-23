# Test first

A function that tests for a leap year, written after its tests. The folder has no program of its
own, only the tests.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/leap_year_test -r compact --rng-seed 1

On Windows the program is `build\leap_year_test.exe`.

## Output

    RNG seed: 1
    All tests passed (4 assertions in 4 test cases)
