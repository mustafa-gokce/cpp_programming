#include "../include/World.h"

#include <algorithm>
#include <sstream>

#include "../include/Guard.h"
#include "../include/Merchant.h"

namespace text_game::World {

bool World::load(std::istream &input)
{
    // text and exit belong to the room named last
    std::string roomName;
    std::string line;
    while (std::getline(input, line)) {
        if (!this->readLine(line, roomName)) {
            return false;
        }
    }

    // every room needs a text
    for (const auto &[name, room] : this->rooms) {
        if (room.getText().empty()) {
            return false;
        }
    }

    // a lock or a guard must not wait for a missing item
    for (const std::string &keyName : this->keyNames) {
        if (this->itemNames.count(keyName) == 0) {
            return false;
        }
    }

    // an empty or missing file has no room
    return !this->rooms.empty();
}

const Room::Room *World::getRoom(const std::string &name) const
{
    // find never adds a room
    const std::map<std::string, Room::Room>::const_iterator found = this->rooms.find(name);
    if (found == this->rooms.end()) {
        return nullptr;
    }

    // the address of the room in the map
    return &found->second;
}

Room::Room *World::getRoomToChange(const std::string &name)
{
    // the player can change this room
    const std::map<std::string, Room::Room>::iterator found = this->rooms.find(name);
    if (found == this->rooms.end()) {
        return nullptr;
    }

    return &found->second;
}

Character::Character *World::getCharacter(const std::string &roomName)
{
    // find never adds an empty owner
    const std::map<std::string, std::unique_ptr<Character::Character>>::iterator found
        = this->characters.find(roomName);
    if (found == this->characters.end()) {
        return nullptr;
    }

    // get lends the address, the map stays the owner
    return found->second.get();
}

std::string World::getStartName() const
{
    return this->startName;
}

std::string World::getGoalName() const
{
    return this->goalName;
}

std::size_t World::getRoomCount() const
{
    return this->rooms.size();
}

std::string World::getMissingRoomName() const
{
    // the rooms are all known only after the whole file
    const std::vector<std::string>::const_iterator found
        = std::find_if(this->targets.begin(), this->targets.end(), [this](const std::string &name) {
              return this->getRoom(name) == nullptr;
          });
    if (found == this->targets.end()) {
        return std::string();
    }

    return *found;
}

bool World::readLine(const std::string &line, std::string &roomName)
{
    // the first word says what the line is
    std::istringstream words(line);
    std::string keyword;
    words >> keyword;

    // an empty line is allowed
    if (keyword.empty()) {
        return true;
    }

    // a new room, its name is one word
    if (keyword == "room") {
        std::string name;
        std::string extra;
        words >> name >> extra;
        if (name.empty() || !extra.empty() || this->rooms.count(name) != 0) {
            return false;
        }

        // the map sorts its names, so the first one is kept here
        if (this->rooms.empty()) {
            this->startName = name;
        }
        this->rooms[name] = Room::Room();
        roomName = name;
        return true;
    }

    // the goal can stand anywhere, but only once
    if (keyword == "goal") {
        std::string target;
        std::string extra;
        words >> target >> extra;
        if (target.empty() || !extra.empty() || !this->goalName.empty()) {
            return false;
        }

        // checked after loading, like the target of an exit
        this->goalName = target;
        this->targets.push_back(target);
        return true;
    }

    // the other lines need a room above them
    if (roomName.empty()) {
        return false;
    }
    Room::Room &room = this->rooms[roomName];

    // the text is the rest of the line, only one for each room
    if (keyword == "text") {
        std::string description;
        std::getline(words >> std::ws, description);
        return room.getText().empty() && room.setText(description);
    }

    // an exit has a direction and the name of a room
    if (keyword == "exit") {
        std::string direction;
        std::string target;
        std::string extra;
        words >> direction >> target >> extra;
        if (!extra.empty() || !room.addExit(direction, target)) {
            return false;
        }

        // the target is checked after loading
        this->targets.push_back(target);
        return true;
    }

    // an item is one word and exists only once
    if (keyword == "item") {
        std::string item;
        std::string extra;
        words >> item >> extra;
        if (!extra.empty() || this->itemNames.count(item) != 0) {
            return false;
        }

        // the room refuses an empty name
        this->itemNames.insert(item);
        return room.addItem(item);
    }

    // a lock has the direction of an exit and an item
    if (keyword == "lock") {
        std::string direction;
        std::string item;
        std::string extra;
        words >> direction >> item >> extra;
        if (!extra.empty() || !room.addLock(direction, item)) {
            return false;
        }

        // the key is checked after loading
        this->keyNames.insert(item);
        return true;
    }

    // a guard line names the item, one guard or merchant in a room
    if (keyword == "guard") {
        std::string item;
        std::string extra;
        words >> item >> extra;
        if (item.empty() || !extra.empty() || this->characters.count(roomName) != 0) {
            return false;
        }

        // the item is checked after loading, like a key
        this->keyNames.insert(item);
        this->characters[roomName].reset(new Guard::Guard(item));
        return true;
    }

    // a merchant line has no other word
    if (keyword == "merchant") {
        std::string extra;
        words >> extra;
        if (!extra.empty() || this->characters.count(roomName) != 0) {
            return false;
        }

        this->characters[roomName].reset(new Merchant::Merchant());
        return true;
    }

    // an unknown keyword
    return false;
}

} // namespace text_game::World
