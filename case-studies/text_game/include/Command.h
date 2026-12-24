#ifndef TEXT_GAME_COMMAND_H
#define TEXT_GAME_COMMAND_H

#include <cstdint>
#include <map>
#include <string>

namespace text_game::Command {

/*
 * What the player wants to do.
 */
enum class CommandType : uint8_t {
    UNKNOWN = 0, // not understood
    LOOK,        // describe the room
    GO,          // walk in a direction
    TAKE,        // pick up an item
    DROP,        // put an item down
    INVENTORY,   // list the items of the player
    TALK,        // talk to someone in the room
    HELP,        // name the commands
    QUIT         // end the game
};

// one line of the player, understood
struct Command
{
    CommandType type; // what to do
    std::string word; // with what, can be empty
};

/*
 * Get every word that the game knows, with its command.
 */
[[nodiscard]] std::map<std::string, CommandType> getCommandTypes();

/*
 * Turn a line such as "go north" into a command.
 * An unknown first word or more than two words give UNKNOWN.
 */
[[nodiscard]] Command parseCommand(const std::string &line);

} // namespace text_game::Command

#endif // TEXT_GAME_COMMAND_H
