#ifndef TEXT_GAME_ROOM_H
#define TEXT_GAME_ROOM_H

#include <map>
#include <string>

namespace text_game::Room {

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
     * Get the name of the room in a direction.
     * Without an exit the text is empty.
     */
    [[nodiscard]] std::string getRoomNameWithDirection(const std::string &direction) const;

    /*
     * Get the directions of all exits.
     * They are sorted from A to Z.
     */
    [[nodiscard]] std::string getDirections() const;

private:
    std::string text;                         // description of the room
    std::map<std::string, std::string> exits; // names of the next rooms by direction
};

} // namespace text_game::Room

#endif // TEXT_GAME_ROOM_H
