#include "../include/Command.h"

#include <map>
#include <sstream>

namespace text_game::Command {

Command parseCommand(const std::string &line)
{
    // the words that the game knows
    const std::map<std::string, CommandType> types = {
        {"look", CommandType::LOOK},
        {"go", CommandType::GO},
        {"take", CommandType::TAKE},
        {"drop", CommandType::DROP},
        {"inventory", CommandType::INVENTORY},
        {"quit", CommandType::QUIT},
    };

    // >> reads word by word and skips blanks
    std::istringstream input(line);
    std::string verb;
    std::string word;
    std::string extra;
    input >> verb >> word >> extra;

    // find never adds a word to the map
    const std::map<std::string, CommandType>::const_iterator found = types.find(verb);
    if (found == types.end() || !extra.empty()) {
        return Command{CommandType::UNKNOWN, std::string()};
    }

    return Command{found->second, word};
}

} // namespace text_game::Command
