#include "../include/Command.h"

#include <sstream>

namespace text_game::Command {

std::string fromCommandType(const CommandType commandType)
{
    switch (commandType) {
    case CommandType::LOOK: {
        return "look";
    }
    case CommandType::GO: {
        return "go";
    }
    case CommandType::TAKE: {
        return "take";
    }
    case CommandType::DROP: {
        return "drop";
    }
    case CommandType::INVENTORY: {
        return "inventory";
    }
    case CommandType::TALK: {
        return "talk";
    }
    case CommandType::HELP: {
        return "help";
    }
    case CommandType::QUIT: {
        return "quit";
    }
    case CommandType::UNKNOWN:
    default: {
        return "unknown";
    }
    }
}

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
    if (commandType == "talk") {
        return CommandType::TALK;
    }
    if (commandType == "help") {
        return CommandType::HELP;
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
