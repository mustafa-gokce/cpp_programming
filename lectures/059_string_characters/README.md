# Characters in a string

Functions that look at the characters of a text, search in it and cut out parts. The folder has
no program of its own, only the tests.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/words_test -r compact --rng-seed 1

On Windows the program is `build\words_test.exe`.

## Output

    RNG seed: 1
    All tests passed (6 assertions in 6 test cases)
