#ifndef TEXT_GAME_WORLD_H
#define TEXT_GAME_WORLD_H

#include <istream>
#include <map>
#include <string>

#include "../include/Room.h"

namespace text_game::World {

// all rooms of one game
class World
{
public:
    /*
     * Read the rooms from a file or from a text in memory.
     * A line starts with room, text or exit.
     * A wrong line, a room without text or no room at all gives false.
     */
    [[nodiscard]] bool load(std::istream &input);

    /*
     * Get the room with a name, or nullptr when there is none.
     */
    [[nodiscard]] const Room::Room *getRoom(const std::string &name) const;

private:
    /*
     * Put one line into the world.
     * The line "room" changes the name of the present room.
     */
    [[nodiscard]] bool readLine(const std::string &line, std::string &roomName);

private:
    std::map<std::string, Room::Room> rooms; // name, room
};

} // namespace text_game::World

#endif // TEXT_GAME_WORLD_H
