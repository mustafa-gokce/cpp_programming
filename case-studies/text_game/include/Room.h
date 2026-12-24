#ifndef TEXT_GAME_ROOM_H
#define TEXT_GAME_ROOM_H

#include <map>
#include <set>
#include <string>

namespace text_game::Room {

/*
 * Join the names of items with commas.
 * Without items the text is empty.
 */
[[nodiscard]] std::string joinItems(const std::set<std::string> &items);

// one place in the game
class Room
{
public:
    /*
     * Set the description of the room.
     * An empty text is refused.
     */
    [[nodiscard]] bool setText(const std::string &description);

    /*
     * Add a way to another room.
     * An empty word is refused.
     * A direction can be used only once.
     */
    [[nodiscard]] bool addExit(const std::string &direction, const std::string &roomName);

    /*
     * Get the description of the room.
     */
    [[nodiscard]] std::string getText() const;

    /*
     * Get the name of the room in a direction.
     * Without an exit the text is empty.
     */
    [[nodiscard]] std::string getNextRoomName(const std::string &direction) const;

    /*
     * Get the directions of all exits.
     * They are sorted from A to Z.
     */
    [[nodiscard]] std::string getDirections() const;

    /*
     * Put an item into the room.
     * An empty word or an item that is already here is refused.
     */
    [[nodiscard]] bool addItem(const std::string &item);

    /*
     * Take an item out of the room.
     * The result is false when the item is not here.
     */
    [[nodiscard]] bool removeItem(const std::string &item);

    /*
     * Get the names of all items in the room.
     * They are sorted from A to Z.
     */
    [[nodiscard]] std::string getItemList() const;

private:
    std::string text; // description

    std::map<std::string, std::string> exits; // direction, room

    std::set<std::string> items; // things that lie here
};

} // namespace text_game::Room

#endif // TEXT_GAME_ROOM_H
