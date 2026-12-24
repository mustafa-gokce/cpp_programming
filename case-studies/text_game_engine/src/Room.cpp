#include "../include/Room.h"

namespace text_game::Room {

std::string Room::getText() const
{
    // expose the text
    return this->text;
}

bool Room::setText(const std::string &text)
{
    // text must not be empty, a room without one shows nothing
    if (text.empty()) {
        return false;
    }

    // a new text replaces the old one
    this->text = text;

    // the room has its text
    return true;
}

bool Room::addExit(const std::string &direction, const std::string &roomName)
{
    // direction and name must not be empty
    if (direction.empty() || roomName.empty()) {
        return false;
    }

    // direction must be new, the first exit stays
    if (this->exits.count(direction) != 0) {
        return false;
    }

    // the direction is new, so [] adds it
    this->exits[direction] = roomName;

    // the exit is open
    return true;
}

std::string Room::getRoomNameWithDirection(const std::string &direction) const
{
    // exit must exist, find never adds one
    const std::map<std::string, std::string>::const_iterator iterator = this->exits.find(direction);
    if (iterator == this->exits.cend()) {
        return {};
    }

    // expose the room behind the exit
    return iterator->second;
}

std::string Room::getDirections() const
{
    // a map visits its keys in sorted order
    std::string list;
    for (const auto &[direction, roomName] : this->exits) {
        // a comma only between two directions
        if (!list.empty()) {
            list += ", ";
        }
        list += direction;
    }

    // expose the list
    return list;
}

} // namespace text_game::Room
