#ifndef TEXT_GAME_ROOM_H
#define TEXT_GAME_ROOM_H

#include <map>
#include <set>
#include <string>

namespace text_game::Room {

/*
 * Join names with commas, sorted from A to Z.
 * Without names the text is empty.
 */
[[nodiscard]] std::string joinNames(const std::set<std::string> &names);

/*
 * One place in the game.
 */
class Room final
{
public:
    /*
     * Get the description of the room.
     */
    [[nodiscard]] std::string getText() const;

    /*
     * Set the description of the room.
     * An empty text is refused.
     */
    [[nodiscard]] bool setText(const std::string &text);

    /*
     * Add a way to another room.
     * An empty word is refused.
     * A direction can be used only once.
     */
    [[nodiscard]] bool addExit(const std::string &direction, const std::string &roomName);

    /*
     * Lock an exit, so that only an item opens it.
     * An empty word or a direction without an exit is refused.
     * An exit can be locked only once.
     */
    [[nodiscard]] bool addLock(const std::string &direction, const std::string &item);

    /*
     * Get the name of the room in a direction.
     * Without an exit the text is empty.
     */
    [[nodiscard]] std::string getRoomNameWithDirection(const std::string &direction) const;

    /*
     * Get the item that opens the exit in a direction.
     * Without a lock the text is empty.
     */
    [[nodiscard]] std::string getKeyNameWithDirection(const std::string &direction) const;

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
    std::string text;                         // description of the room
    std::map<std::string, std::string> exits; // names of the next rooms by direction
    std::map<std::string, std::string> locks; // names of the keys by direction
    std::set<std::string> items;              // items that lie in the room
};

} // namespace text_game::Room

#endif // TEXT_GAME_ROOM_H
