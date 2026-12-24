#include <fstream>
#include <iostream>
#include <string>

#include "include/World.h"

int main(int argc, char *argv[])
{
    // world file must be given, the name of the program counts too
    static constexpr int argumentCount = 2;
    if (argc != argumentCount) {
        std::cerr << "Usage: text_game FILE\n";
        return 1;
    }
    const std::string path = argv[1];

    // file must be open, a missing one cannot be opened
    std::ifstream input(path);
    if (!input) {
        std::cerr << "Cannot read the world: " << path << '\n';
        return 1;
    }

    // world must be right, a wrong line or room ends the program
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
