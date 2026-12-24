# Text game engine

An engine for games that are played by typing commands. `parseCommand` turns a line such as `go north` into a command type and a word. The class `Room` keeps the description of a room, its exits and its items. The class `World` reads the rooms from a file such as `data/cellar.txt` and names a room that an exit or the goal needs but the file does not have. The first room of the file is the start. The class `Game` holds the world and the place of the player, and answers each line with a text. The program `text_game` loads such a file and reads commands until `quit`; `look` describes the room, and `go north` walks through an exit. `take key` and `drop key` move an item between the room and the player, and `inventory` lists what the player has. A line `item key` in the world file puts an item into a room. A line `lock north key` below an exit locks it: the player passes only while carrying the key. A line `goal cellar` names the room to reach; `go` says when the player is there, and a file without a goal works too. `data/tower.txt` is a second world for the same program. `help` names the commands. The abstract class `Character` is the base of `Guard`, who looks for an item, and `Merchant`, who greets the player differently after the first visit. A line `guard lamp` or `merchant` in the world file puts such a character into a room, at most one in each; the world owns it with a `std::unique_ptr`, and `talk` asks it for its answer.

```
cmake -S . -B build
cmake --build build
./build/text_game data/cellar.txt
./build/text_game data/tower.txt
cd build && ctest --output-on-failure
```
