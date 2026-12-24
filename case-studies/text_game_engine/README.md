# Text game engine

An engine for games that are played by typing commands such as `go north`. All of a game comes
from a file, the second one is `data/tower.txt`.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/text_game data/cellar.txt
    cd build && ctest --output-on-failure

On Windows the program is `build\text_game.exe`.
In PowerShell type `cd build` and `ctest --output-on-failure` on two lines.

## Output

    > take key
    You take the key.
    > go north
    A cold cellar.
    Exits: south
    You have reached the goal.
    > quit
    Goodbye.
