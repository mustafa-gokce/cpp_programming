#ifndef TEXT_GAME_WORLD_H
#define TEXT_GAME_WORLD_H

#include <cstddef>
#include <istream>
#include <map>
#include <string>
#include <vector>

#include "../include/Room.h"

namespace text_game::World {

// all rooms of one game
class World
{
public:
    /*
     * Read the rooms from a file or from a text in memory.
     * A line starts with room, text or exit.
     * The first room of the file is the start.
     * A wrong line, a room without text or no room at all gives false.
     */
    [[nodiscard]] bool load(std::istream &input);

    /*
     * Get the room with a name, or nullptr when there is none.
     */
    [[nodiscard]] const Room::Room *getRoom(const std::string &name) const;

    /*
     * Get the name of the first room of the file.
     */
    [[nodiscard]] std::string getStartName() const;

    /*
     * Get the number of rooms.
     */
    [[nodiscard]] std::size_t getRoomCount() const;

    /*
     * Get the first name of an exit that has no room.
     * The text is empty when every exit leads to a room.
     * Call it after a successful load.
     */
    [[nodiscard]] std::string getMissingRoomName() const;

private:
    /*
     * Put one line into the world.
     * The line "room" changes the name of the present room.
     */
    [[nodiscard]] bool readLine(const std::string &line, std::string &roomName);

private:
    std::map<std::string, Room::Room> rooms; // name, room

    std::string startName; // first room of the file

    std::vector<std::string> targets; // rooms that exits name
};

} // namespace text_game::World

#endif // TEXT_GAME_WORLD_H
