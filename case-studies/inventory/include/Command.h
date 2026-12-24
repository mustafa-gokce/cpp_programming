#ifndef INVENTORY_COMMAND_H
#define INVENTORY_COMMAND_H

#include <cstdint>
#include <string>
#include <vector>

namespace inventory::Command {

/*
 * What the user wants to do with the stock.
 */
enum class CommandType : uint8_t {
    UNKNOWN = 0, // not understood
    LOW = 1,     // print the items below their minimum
    ADD = 2,     // add pieces to an item
    TAKE = 3,    // take pieces of an item
};

/*
 * String to command type.
 */
CommandType toCommandType(const std::string &commandType);

/*
 * Get whether the words are FILE low, FILE add NAME COUNT or FILE take NAME COUNT.
 */
[[nodiscard]] bool isValidCall(const std::vector<std::string> &words);

} // namespace inventory::Command

#endif // INVENTORY_COMMAND_H
