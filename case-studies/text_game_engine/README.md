# Text game engine

An engine for games that are played by typing commands such as `go north`. The file of a world
puts a guard or a merchant into a room, and `talk` asks them.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/text_game data/cellar.txt
    cd build && ctest --output-on-failure

On Windows the program is `build\text_game.exe`.
In PowerShell type `cd build` and `ctest --output-on-failure` on two lines.

## Output

    > talk
    Guard: I am looking for the lamp.
    > take lamp
    You take the lamp.
    > talk
    Guard: Good, you have the lamp.
    > quit
    Goodbye.
