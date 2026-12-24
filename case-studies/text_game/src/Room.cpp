#include "../include/Room.h"

#include <algorithm>

namespace text_game::Room {

std::string joinItems(const std::set<std::string> &items)
{
    // a set visits its names in sorted order
    std::string list;
    std::for_each(items.begin(), items.end(), [&list](const std::string &item) {
        // a comma only between two names
        if (!list.empty()) {
            list += ", ";
        }
        list += item;
    });

    return list;
}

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

bool Room::addLock(const std::string &direction, const std::string &item)
{
    // only an exit can be locked
    if (item.empty() || this->exits.count(direction) == 0) {
        return false;
    }

    // the first lock stays
    if (this->locks.count(direction) != 0) {
        return false;
    }

    this->locks[direction] = item;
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

std::string Room::getKeyName(const std::string &direction) const
{
    // find never adds a lock
    const std::map<std::string, std::string>::const_iterator found = this->locks.find(direction);
    if (found == this->locks.end()) {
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

bool Room::addItem(const std::string &item)
{
    // a name is needed, and a set holds it only once
    if (item.empty() || this->items.count(item) != 0) {
        return false;
    }

    this->items.insert(item);
    return true;
}

bool Room::removeItem(const std::string &item)
{
    // erase says how many items it removed
    return this->items.erase(item) != 0;
}

std::string Room::getItemList() const
{
    return joinItems(this->items);
}

} // namespace text_game::Room
