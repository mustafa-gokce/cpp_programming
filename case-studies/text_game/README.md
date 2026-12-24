# Text game engine

An engine for games that are played by typing commands. `parseCommand` turns a line such as `go north` into a command type and a word. The class `Room` keeps the description of a room and its exits. The class `World` reads the rooms from a file such as `data/cellar.txt` and names an exit that leads to no room. The first room of the file is the start. The class `Game` holds the world and the place of the player, and answers each line with a text. The program `text_game` loads such a file and reads commands until `quit`; `look` describes the room, and `go north` walks through an exit.

```
cmake -S . -B build
cmake --build build
./build/text_game data/cellar.txt
cd build && ctest --output-on-failure
```
