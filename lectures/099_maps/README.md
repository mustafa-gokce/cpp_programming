# std::map

A phone book that finds a number by its name in a `std::map`. The folder has no program of its
own, only the tests.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/phone_book_test -r compact --rng-seed 1

On Windows the program is `build\phone_book_test.exe`.

## Output

    RNG seed: 1
    All tests passed (7 assertions in 4 test cases)
