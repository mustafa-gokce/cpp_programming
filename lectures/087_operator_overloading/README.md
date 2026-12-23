# Operator overloading

A date has its own `operator==`, so two dates are compared like numbers. The folder has no
program of its own, only the tests.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/date_test -r compact --rng-seed 1

On Windows the program is `build\date_test.exe`.

## Output

    RNG seed: 1
    All tests passed (4 assertions in 2 test cases)
