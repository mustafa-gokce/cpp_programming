# Text game engine

An engine for games that are played by typing commands such as `go north`. The rooms come from
a file. The program refuses a wrong line and an exit that leads to no room.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/text_game data/cellar.txt
    cd build && ctest --output-on-failure

On Windows the program is `build\text_game.exe`.
In PowerShell type `cd build` and `ctest --output-on-failure` on two lines.

## Output

    Rooms: 2
