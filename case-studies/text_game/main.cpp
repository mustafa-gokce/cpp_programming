#include <fstream>
#include <iostream>
#include <string>

#include "include/World.h"

int main(int argc, char *argv[])
{
    // the name of the world file is needed
    if (argc != 2) {
        std::cerr << "Usage: text_game FILE\n";
        return 1;
    }
    const std::string path = argv[1];

    // a missing file cannot be opened
    std::ifstream input(path);
    if (!input) {
        std::cerr << "Cannot read the world: " << path << '\n';
        return 1;
    }

    // stop at a wrong line or room
    text_game::World::World world;
    if (!world.load(input)) {
        std::cerr << "Wrong world file: " << path << '\n';
        return 1;
    }

    // every exit must lead to a room
    const std::string missingName = world.getMissingRoomName();
    if (!missingName.empty()) {
        std::cerr << "Exit to a missing room: " << missingName << '\n';
        return 1;
    }

    // the world is ready for the game
    std::cout << "Rooms: " << world.getRoomCount() << '\n';
}
