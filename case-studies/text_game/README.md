# Text game engine

An engine for games that are played by typing commands. `parseCommand` turns a line such as `go north` into a command type and a word. The class `Room` keeps the description of a room and its exits. The class `World` reads the rooms from a file such as `data/cellar.txt`.

```
cmake -S . -B build
cmake --build build
cd build && ctest --output-on-failure
```
