#ifndef TEXT_GAME_WORLD_H
#define TEXT_GAME_WORLD_H

#include <cstddef>
#include <istream>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "../include/Character.h"
#include "../include/Room.h"

namespace text_game::World {

// all rooms and characters of one game
class World
{
public:
    /*
     * Read the rooms from a file or from a text in memory.
     * A line starts with room, text, exit, item, lock, guard, merchant or goal.
     * The first room of the file is the start.
     * An item can stand only once in the file.
     * A lock stands below its exit, and its key is an item of the file.
     * A room has at most one character.
     * A guard looks for an item of the file.
     * A world has at most one goal, a single room name.
     * A wrong line, a room without text or no room at all gives false.
     */
    [[nodiscard]] bool load(std::istream &input);

    /*
     * Get the room with a name, or nullptr when there is none.
     */
    [[nodiscard]] const Room::Room *getRoom(const std::string &name) const;

    /*
     * Get the same room, to take or drop an item in it.
     */
    [[nodiscard]] Room::Room *getRoomToChange(const std::string &name);

    /*
     * Get the character in a room, or nullptr when there is none.
     * The world stays the owner.
     */
    [[nodiscard]] Character::Character *getCharacter(const std::string &roomName);

    /*
     * Get the name of the first room of the file.
     */
    [[nodiscard]] std::string getStartName() const;

    /*
     * Get the name of the goal room.
     * Without a goal the text is empty.
     */
    [[nodiscard]] std::string getGoalName() const;

    /*
     * Get the number of rooms.
     */
    [[nodiscard]] std::size_t getRoomCount() const;

    /*
     * Get the first name of an exit or a goal that has no room.
     * The text is empty when no room is missing.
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
    std::string goalName;  // room to reach, can be empty

    std::vector<std::string> targets; // rooms named by exits and goal

    std::set<std::string> itemNames; // every item of the file

    std::set<std::string> keyNames; // items that locks and guards name

    std::map<std::string, std::unique_ptr<Character::Character>> characters; // by room
};

} // namespace text_game::World

#endif // TEXT_GAME_WORLD_H
