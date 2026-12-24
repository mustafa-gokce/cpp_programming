#ifndef TEXT_GAME_WORLD_H
#define TEXT_GAME_WORLD_H

#include <cstdint>
#include <istream>
#include <map>
#include <string>

#include "../include/Room.h"

namespace text_game::World {

/*
 * What a line of a world file says.
 */
enum class KeywordType : uint8_t {
    UNKNOWN = 0, // not understood
    ROOM = 1,    // name of a new room
    TEXT = 2,    // description of the room
    EXIT = 3,    // way to another room
};

/*
 * String to keyword type.
 */
KeywordType toKeywordType(const std::string &keywordType);

class World final
{
public:
    /*
     * All rooms of one game.
     * A new world is empty.
     */
    World();
    ~World();

    // delete copy constructor and copy assignment operator
    World(const World &) = delete;
    World &operator=(const World &) = delete;

    // delete move constructor and move assignment operator
    World(World &&) = delete;
    World &operator=(World &&) = delete;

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
    [[nodiscard]] const Room::Room *getRoomWithName(const std::string &name) const;

private:
    /*
     * Put one line into the world.
     * The line "room" changes the name of the present room.
     */
    [[nodiscard]] bool readLine(const std::string &line, std::string &roomName);

    /*
     * Read the name of a new room.
     * It becomes the present room.
     */
    [[nodiscard]] bool readRoom(std::istream &words, std::string &roomName);

    /*
     * Read the description of the present room.
     */
    [[nodiscard]] bool readText(std::istream &words, const std::string &roomName);

    /*
     * Read an exit of the present room, a direction and the name of a room.
     */
    [[nodiscard]] bool readExit(std::istream &words, const std::string &roomName);

private:
    std::map<std::string, Room::Room> rooms; // rooms by their name
};

} // namespace text_game::World

#endif // TEXT_GAME_WORLD_H
