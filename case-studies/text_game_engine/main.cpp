#include <fstream>
#include <iostream>
#include <string>

#include "include/Game.h"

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

    // world must be right, a broken one is not played
    text_game::Game::Game game;
    if (!game.load(input)) {
        const std::string missingName = game.getMissingRoomName();
        if (!missingName.empty()) {
            std::cerr << "Exit to a missing room: " << missingName << '\n';
            return 1;
        }
        std::cerr << "Wrong world file: " << path << '\n';
        return 1;
    }

    // one command on each line, until quit
    std::string line;
    while (!game.getFinished()) {
        std::cout << "> ";

        // line must be readable, the input can also end without quit
        if (!std::getline(std::cin, line)) {
            std::cout << '\n';
            break;
        }
        std::cout << game.execute(line) << '\n';
    }
}
