#include "../include/Command.h"

#include <sstream>

namespace text_game::Command {

std::map<std::string, CommandType> getCommandTypes()
{
    // the only list of the words that the game knows
    return {
        {"look", CommandType::LOOK},
        {"go", CommandType::GO},
        {"take", CommandType::TAKE},
        {"drop", CommandType::DROP},
        {"inventory", CommandType::INVENTORY},
        {"talk", CommandType::TALK},
        {"help", CommandType::HELP},
        {"quit", CommandType::QUIT},
    };
}

Command parseCommand(const std::string &line)
{
    // >> reads word by word and skips blanks
    std::istringstream input(line);
    std::string verb;
    std::string word;
    std::string extra;
    input >> verb >> word >> extra;

    // find never adds a word to the map
    const std::map<std::string, CommandType> types = getCommandTypes();
    const std::map<std::string, CommandType>::const_iterator found = types.find(verb);
    if (found == types.end() || !extra.empty()) {
        return Command{CommandType::UNKNOWN, std::string()};
    }

    return Command{found->second, word};
}

} // namespace text_game::Command
