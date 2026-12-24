# Text game engine

An engine for games that are played by typing commands such as `go north`. The rooms come from
a file, and the player starts in its first room. `look` describes the room and `quit` ends the
game.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/text_game data/cellar.txt
    cd build && ctest --output-on-failure

On Windows the program is `build\text_game.exe`.
In PowerShell type `cd build` and `ctest --output-on-failure` on two lines.

## Output

    > look
    A dry hall.
    Exits: north
    > quit
    Goodbye.
