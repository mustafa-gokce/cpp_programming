# Text game engine

An engine for games that are played by typing commands such as `go north`. The rooms and their
items come from a file. `take key` and `drop key` move an item between the room and the player,
and `inventory` lists what the player has.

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
    > inventory
    You have: key
    > quit
    Goodbye.
