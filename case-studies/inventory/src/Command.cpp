#include "../include/Command.h"

#include <cstddef>

namespace inventory::Command {

CommandType toCommandType(const std::string &commandType)
{
    if (commandType == "low") {
        return CommandType::LOW;
    }
    if (commandType == "add") {
        return CommandType::ADD;
    }
    if (commandType == "take") {
        return CommandType::TAKE;
    }
    return CommandType::UNKNOWN;
}

bool isValidCall(const std::vector<std::string> &words)
{
    // file and command must be there
    static constexpr std::size_t lowSize = 2;
    if (words.size() < lowSize) {
        return false;
    }

    // FILE low, or FILE add NAME COUNT, or the same with take
    static constexpr std::size_t changeSize = 4;
    const CommandType commandType = toCommandType(words.at(1));
    const bool low = commandType == CommandType::LOW && words.size() == lowSize;
    const bool changing = (commandType == CommandType::ADD || commandType == CommandType::TAKE)
                          && words.size() == changeSize;

    // one of the two forms is enough
    return low || changing;
}

} // namespace inventory::Command
