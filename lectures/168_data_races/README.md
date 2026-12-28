# Shared counter

Two threads add one to the same variable, a million times each, without any protection. This
data race is there on purpose: the program shows that steps get lost.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/shared_counter

On Windows the program is `build\shared_counter.exe`.

## Output

The number changes from run to run and is usually less than 2000000, for example:

    counter: 1042485
