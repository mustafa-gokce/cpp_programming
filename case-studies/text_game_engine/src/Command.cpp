#include "../include/Command.h"

#include <sstream>

namespace text_game::Command {

CommandType toCommandType(const std::string &commandType)
{
    if (commandType == "look") {
        return CommandType::LOOK;
    }
    if (commandType == "go") {
        return CommandType::GO;
    }
    if (commandType == "take") {
        return CommandType::TAKE;
    }
    if (commandType == "drop") {
        return CommandType::DROP;
    }
    if (commandType == "inventory") {
        return CommandType::INVENTORY;
    }
    if (commandType == "quit") {
        return CommandType::QUIT;
    }
    return CommandType::UNKNOWN;
}

Command parseCommand(const std::string &line)
{
    // >> reads word by word and skips blanks
    std::istringstream input(line);
    std::string verb;
    std::string word;
    std::string extra;
    input >> verb >> word >> extra;

    // first word must be known, and no third word may follow
    const CommandType type = toCommandType(verb);
    if (type == CommandType::UNKNOWN || !extra.empty()) {
        return {};
    }

    // expose the command with its second word
    return Command{type, word};
}

} // namespace text_game::Command
