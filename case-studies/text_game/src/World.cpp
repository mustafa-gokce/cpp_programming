#include "../include/World.h"

#include <sstream>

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
        this->rooms[name] = Room::Room();
        roomName = name;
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
        return extra.empty() && room.addExit(direction, target);
    }

    // an unknown keyword
    return false;
}

} // namespace text_game::World
