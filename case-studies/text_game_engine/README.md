# Text game engine

An engine for games that are played by typing commands such as `go north`. The rooms, items and
locks come from a file. A guard and a merchant are written and tested, but no room has them
yet.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/text_game data/cellar.txt
    cd build && ctest --output-on-failure

On Windows the program is `build\text_game.exe`.
In PowerShell type `cd build` and `ctest --output-on-failure` on two lines.

## Output

    > help
    Commands: drop, go, help, inventory, look, quit, take
    > quit
    Goodbye.
