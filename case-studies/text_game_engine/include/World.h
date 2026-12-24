#ifndef TEXT_GAME_WORLD_H
#define TEXT_GAME_WORLD_H

#include <cstddef>
#include <cstdint>
#include <istream>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "../include/GenericCharacter.h"
#include "../include/Room.h"

namespace text_game::World {

/*
 * What a line of a world file says.
 */
enum class KeywordType : uint8_t {
    UNKNOWN = 0,  // not understood
    ROOM = 1,     // name of a new room
    TEXT = 2,     // description of the room
    EXIT = 3,     // way to another room
    ITEM = 4,     // item in the room
    LOCK = 5,     // lock of an exit with its key
    GUARD = 6,    // guard with the item that he wants
    MERCHANT = 7, // merchant in the room
    GOAL = 8,     // room that the player has to reach
};

/*
 * String to keyword type.
 */
KeywordType toKeywordType(const std::string &keywordType);

class World final
{
public:
    /*
     * All rooms and characters of one game.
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
    [[nodiscard]] const Room::Room *getRoomWithName(const std::string &name) const;

    /*
     * Get the same room, to take or drop an item in it.
     */
    [[nodiscard]] Room::Room *getRoomToChangeWithName(const std::string &name);

    /*
     * Get the character in a room, or nullptr when there is none.
     * The world stays the owner.
     */
    [[nodiscard]] GenericCharacter::GenericCharacter *getCharacterWithRoomName(
        const std::string &roomName);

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
     * Get the first room name that an exit or the goal needs and the file does not have.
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

    /*
     * Put one line into the present room.
     * The keyword chooses the function that reads the other words.
     */
    [[nodiscard]] bool readRoomLine(KeywordType keywordType,
                                    std::istream &words,
                                    const std::string &roomName);

    /*
     * Read the name of a new room.
     * It becomes the present room.
     */
    [[nodiscard]] bool readRoom(std::istream &words, std::string &roomName);

    /*
     * Read the name of the goal room.
     */
    [[nodiscard]] bool readGoal(std::istream &words);

    /*
     * Read the description of the present room.
     */
    [[nodiscard]] bool readText(std::istream &words, const std::string &roomName);

    /*
     * Read an exit of the present room, a direction and the name of a room.
     */
    [[nodiscard]] bool readExit(std::istream &words, const std::string &roomName);

    /*
     * Read an item that lies in the present room.
     */
    [[nodiscard]] bool readItem(std::istream &words, const std::string &roomName);

    /*
     * Read a lock of the present room, the direction of an exit and its key.
     */
    [[nodiscard]] bool readLock(std::istream &words, const std::string &roomName);

    /*
     * Read the item of a guard and put the guard into the present room.
     */
    [[nodiscard]] bool readGuard(std::istream &words, const std::string &roomName);

    /*
     * Put a merchant into the present room.
     */
    [[nodiscard]] bool readMerchant(std::istream &words, const std::string &roomName);

private:
    std::map<std::string, Room::Room> rooms; // rooms by their name
    std::string startName;                   // name of the first room of the file
    std::string goalName;                    // name of the room to reach, can be empty
    std::vector<std::string> targets;        // names of the rooms that exits and the goal need
    std::set<std::string> itemNames;         // names of all items of the file
    std::set<std::string> keyNames;          // names of the items that locks and guards need
    std::map<std::string, std::unique_ptr<GenericCharacter::GenericCharacter>>
        characters; // characters by the name of their room, owned here
};

} // namespace text_game::World

#endif // TEXT_GAME_WORLD_H
