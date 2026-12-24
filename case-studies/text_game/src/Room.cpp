#include "../include/Room.h"

namespace text_game::Room {

bool Room::setText(const std::string &description)
{
    // a room without a text shows nothing
    if (description.empty()) {
        return false;
    }

    this->text = description;
    return true;
}

bool Room::addExit(const std::string &direction, const std::string &roomName)
{
    // both words are needed
    if (direction.empty() || roomName.empty()) {
        return false;
    }

    // the first exit stays
    if (this->exits.count(direction) != 0) {
        return false;
    }

    this->exits[direction] = roomName;
    return true;
}

std::string Room::getText() const
{
    return this->text;
}

std::string Room::getNextRoomName(const std::string &direction) const
{
    // find never adds an exit
    const std::map<std::string, std::string>::const_iterator found = this->exits.find(direction);
    if (found == this->exits.end()) {
        return std::string();
    }

    return found->second;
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

    return list;
}

} // namespace text_game::Room
