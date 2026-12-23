# Characters in a string

A function that looks at each character of a text and counts its words. The folder has no
program of its own, only the tests.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/words_test -r compact --rng-seed 1

On Windows the program is `build\words_test.exe`.

## Output

    RNG seed: 1
    All tests passed (3 assertions in 3 test cases)
