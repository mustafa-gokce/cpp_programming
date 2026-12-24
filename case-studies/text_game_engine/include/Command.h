#ifndef TEXT_GAME_COMMAND_H
#define TEXT_GAME_COMMAND_H

#include <cstdint>
#include <string>

namespace text_game::Command {

/*
 * What the player wants to do.
 */
enum class CommandType : uint8_t {
    UNKNOWN = 0,   // not understood
    LOOK = 1,      // describe the room
    GO = 2,        // walk in a direction
    TAKE = 3,      // pick up an item
    DROP = 4,      // put an item down
    INVENTORY = 5, // list the items of the player
    TALK = 6,      // talk to someone in the room
    HELP = 7,      // name the commands
    QUIT = 8,      // end the game
};

/*
 * Command type to string.
 */
std::string fromCommandType(CommandType commandType);

/*
 * String to command type.
 * Only the exact word of a command counts, any other text gives UNKNOWN.
 */
CommandType toCommandType(const std::string &commandType);

/*
 * One line of the player, understood.
 */
struct Command
{
    const CommandType type = CommandType::UNKNOWN; // kind of the command
    const std::string word;                        // word behind the command, can be empty
};

/*
 * Turn a line such as "go north" into a command.
 * An unknown first word or more than two words give UNKNOWN.
 */
[[nodiscard]] Command parseCommand(const std::string &line);

} // namespace text_game::Command

#endif // TEXT_GAME_COMMAND_H
