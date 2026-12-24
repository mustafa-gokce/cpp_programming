# Text game engine

An engine for games that are played by typing commands. `parseCommand` turns a line such as `go north` into a command type and a word. The class `Room` keeps the description of a room and its exits. The class `World` reads the rooms from a file such as `data/cellar.txt` and names an exit that leads to no room. The program `text_game` loads such a file and says how many rooms it has.

```
cmake -S . -B build
cmake --build build
./build/text_game data/cellar.txt
cd build && ctest --output-on-failure
```
