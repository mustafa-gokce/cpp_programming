# Text game engine

An engine for games that are played by typing commands such as `go north`. So far it turns such
a line into a command, and a room keeps its description and its exits.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/text_game_test -r compact --rng-seed 1

On Windows the program is `build\text_game_test.exe`.

## Output

The program shows every test, its last line is:

    All tests passed (43 assertions in 13 test cases)
