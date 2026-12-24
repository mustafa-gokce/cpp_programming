# Text game engine

An engine for text games: a line such as `lock north key` in the file of a world locks an exit.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/text_game data/cellar.txt
    cd build && ctest --output-on-failure

On Windows the program is `build\text_game.exe`.
In PowerShell type `cd build` and `ctest --output-on-failure` on two lines.

## Output

    > go north
    The way north is locked.
    > take key
    You take the key.
    > go north
    A cold cellar.
    Exits: south
    > quit
    Goodbye.
