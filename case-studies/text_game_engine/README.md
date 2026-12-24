# Text game engine

An engine for games that are played by typing commands such as `go north`. The rooms come from
a file such as `data/cellar.txt`; `include/World.h` says which lines it may have.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/text_game_test -r compact --rng-seed 1

On Windows the program is `build\text_game_test.exe`.

## Output

The program shows every test, its last line is:

    All tests passed (66 assertions in 18 test cases)
