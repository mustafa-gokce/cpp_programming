#include "../include/Room.h"

#include <algorithm>

namespace text_game::Room {

std::string joinNames(const std::set<std::string> &names)
{
    // a set visits its names in sorted order
    std::string list;
    std::for_each(names.cbegin(), names.cend(), [&list](const std::string &name) {
        // a comma only between two names
        if (!list.empty()) {
            list += ", ";
        }
        list += name;
    });

    // expose the list
    return list;
}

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

bool Room::addLock(const std::string &direction, const std::string &item)
{
    // item must have a name, and the exit must exist
    if (item.empty() || this->exits.count(direction) == 0) {
        return false;
    }

    // exit must have no lock yet, the first one stays
    if (this->locks.count(direction) != 0) {
        return false;
    }

    // the exit has no lock yet
    this->locks[direction] = item;

    // the exit is locked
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

std::string Room::getKeyNameWithDirection(const std::string &direction) const
{
    // lock must exist, find never adds one
    const std::map<std::string, std::string>::const_iterator iterator = this->locks.find(direction);
    if (iterator == this->locks.cend()) {
        return {};
    }

    // expose the name of the key
    return iterator->second;
}

std::string Room::getDirections() const
{
    // collect the directions, they are the keys of the exits
    std::set<std::string> directions;
    for (const auto &[direction, roomName] : this->exits) {
        directions.insert(direction);
    }

    // expose them with commas, as the items
    return joinNames(directions);
}

bool Room::addItem(const std::string &item)
{
    // item must have a name and must be new, a set holds it only once
    if (item.empty() || this->items.count(item) != 0) {
        return false;
    }

    // the name is new, so the item goes in
    this->items.insert(item);

    // the item lies in the room
    return true;
}

bool Room::removeItem(const std::string &item)
{
    // erase says how many items it removed
    return this->items.erase(item) != 0;
}

std::string Room::getItemList() const
{
    // expose the names of the items
    return joinNames(this->items);
}

} // namespace text_game::Room
