# Copy control

A class owns an open file, so it forbids copy and move with `= delete`. The folder has no
program of its own, only the tests.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/counter_file_test -r compact --rng-seed 1

On Windows the program is `build\counter_file_test.exe`.

## Output

    RNG seed: 1
    All tests passed (7 assertions in 2 test cases)
