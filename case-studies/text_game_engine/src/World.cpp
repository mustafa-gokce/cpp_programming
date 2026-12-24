#include "../include/World.h"

#include <algorithm>
#include <sstream>

#include "../include/Guard.h"
#include "../include/Merchant.h"

namespace text_game::World {

/*
 * Get whether the line has no more words.
 */
static bool isAtEnd(std::istream &words)
{
    // read one more word, if there is one
    std::string extra;
    words >> extra;

    // the line ends when there was none
    return extra.empty();
}

KeywordType toKeywordType(const std::string &keywordType)
{
    if (keywordType == "room") {
        return KeywordType::ROOM;
    }
    if (keywordType == "text") {
        return KeywordType::TEXT;
    }
    if (keywordType == "exit") {
        return KeywordType::EXIT;
    }
    if (keywordType == "item") {
        return KeywordType::ITEM;
    }
    if (keywordType == "lock") {
        return KeywordType::LOCK;
    }
    if (keywordType == "guard") {
        return KeywordType::GUARD;
    }
    if (keywordType == "merchant") {
        return KeywordType::MERCHANT;
    }
    if (keywordType == "goal") {
        return KeywordType::GOAL;
    }
    return KeywordType::UNKNOWN;
}

World::World()
    : rooms()
    , startName()
    , goalName()
    , targets()
    , itemNames()
    , keyNames()
    , characters()
{}

World::~World() = default;

bool World::load(std::istream &input)
{
    // remember the room named last, the next lines belong to it
    std::string roomName;
    std::string line;
    while (std::getline(input, line)) {
        if (!this->readLine(line, roomName)) {
            return false;
        }
    }

    // every room must have a text
    for (const auto &[name, room] : this->rooms) {
        if (room.getText().empty()) {
            return false;
        }
    }

    // every item that a lock or a guard names must be in the file
    const auto isMissing = [this](const std::string &keyName) {
        return this->itemNames.count(keyName) == 0;
    };
    if (std::any_of(this->keyNames.cbegin(), this->keyNames.cend(), isMissing)) {
        return false;
    }

    // an empty or missing file has no room
    return !this->rooms.empty();
}

const Room::Room *World::getRoomWithName(const std::string &name) const
{
    // room must exist, find never adds one
    const std::map<std::string, Room::Room>::const_iterator iterator = this->rooms.find(name);
    if (iterator == this->rooms.cend()) {
        return nullptr;
    }

    // the address of the room in the map
    return &iterator->second;
}

Room::Room *World::getRoomToChangeWithName(const std::string &name)
{
    // room must exist, the player can change it
    const std::map<std::string, Room::Room>::iterator iterator = this->rooms.find(name);
    if (iterator == this->rooms.end()) {
        return nullptr;
    }

    // expose the room itself, not a copy
    return &iterator->second;
}

GenericCharacter::GenericCharacter *World::getCharacterWithRoomName(const std::string &roomName)
{
    // room must have a character, count never adds an empty owner
    if (this->characters.count(roomName) == 0) {
        return nullptr;
    }

    // get lends the address, the map stays the owner
    return this->characters.at(roomName).get();
}

std::string World::getStartName() const
{
    // expose the name of the first room
    return this->startName;
}

std::string World::getGoalName() const
{
    // expose the name of the goal
    return this->goalName;
}

std::size_t World::getRoomCount() const
{
    // expose the number of rooms
    return this->rooms.size();
}

std::string World::getMissingRoomName() const
{
    // check every name, the rooms are all known only after the whole file
    const std::vector<std::string>::const_iterator iterator
        = std::find_if(this->targets.cbegin(),
                       this->targets.cend(),
                       [this](const std::string &name) {
                           return this->getRoomWithName(name) == nullptr;
                       });
    if (iterator == this->targets.cend()) {
        return {};
    }

    // expose the first name without a room
    return *iterator;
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

    // a new room needs no room above it
    const KeywordType keywordType = toKeywordType(keyword);
    if (keywordType == KeywordType::ROOM) {
        return this->readRoom(words, roomName);
    }

    // the goal can stand anywhere
    if (keywordType == KeywordType::GOAL) {
        return this->readGoal(words);
    }

    // a room must stand above the other lines
    if (roomName.empty()) {
        return false;
    }

    // they belong to this room
    return this->readRoomLine(keywordType, words, roomName);
}

bool World::readRoomLine(const KeywordType keywordType,
                         std::istream &words,
                         const std::string &roomName)
{
    // each keyword has a function of its own
    if (keywordType == KeywordType::TEXT) {
        return this->readText(words, roomName);
    }
    if (keywordType == KeywordType::EXIT) {
        return this->readExit(words, roomName);
    }
    if (keywordType == KeywordType::ITEM) {
        return this->readItem(words, roomName);
    }
    if (keywordType == KeywordType::LOCK) {
        return this->readLock(words, roomName);
    }
    if (keywordType == KeywordType::GUARD) {
        return this->readGuard(words, roomName);
    }
    if (keywordType == KeywordType::MERCHANT) {
        return this->readMerchant(words, roomName);
    }

    // an unknown keyword
    return false;
}

bool World::readRoom(std::istream &words, std::string &roomName)
{
    // the name must be one word that no other room has
    std::string name;
    words >> name;
    if (name.empty() || !isAtEnd(words) || this->rooms.count(name) != 0) {
        return false;
    }

    // the map sorts its names, so the first one is kept here
    if (this->rooms.empty()) {
        this->startName = name;
    }

    // the next lines belong to the new room
    this->rooms[name] = Room::Room();
    roomName = name;

    // the room waits for its text
    return true;
}

bool World::readGoal(std::istream &words)
{
    // the goal must be one word, and only once in the file
    std::string target;
    words >> target;
    if (target.empty() || !isAtEnd(words) || !this->goalName.empty()) {
        return false;
    }

    // the room is checked after loading, like the target of an exit
    this->goalName = target;
    this->targets.push_back(target);

    // the world has its goal
    return true;
}

bool World::readText(std::istream &words, const std::string &roomName)
{
    // the text is the rest of the line
    std::string text;
    std::getline(words >> std::ws, text);

    // a room must have only one text
    Room::Room &room = this->rooms[roomName];
    if (!room.getText().empty()) {
        return false;
    }

    // the room refuses an empty text
    return room.setText(text);
}

bool World::readExit(std::istream &words, const std::string &roomName)
{
    // exit must have a direction and the name of a room
    std::string direction;
    std::string target;
    words >> direction >> target;
    if (!isAtEnd(words) || !this->rooms[roomName].addExit(direction, target)) {
        return false;
    }

    // the target is checked after loading
    this->targets.push_back(target);

    // the room has its exit
    return true;
}

bool World::readItem(std::istream &words, const std::string &roomName)
{
    // an item must be one word, and only once in the file
    std::string item;
    words >> item;
    if (!isAtEnd(words) || this->itemNames.count(item) != 0) {
        return false;
    }

    // remember the item, so that a second line with it is refused
    this->itemNames.insert(item);

    // the room refuses an empty name
    return this->rooms[roomName].addItem(item);
}

bool World::readLock(std::istream &words, const std::string &roomName)
{
    // lock must have the direction of an exit and an item
    std::string direction;
    std::string item;
    words >> direction >> item;
    if (!isAtEnd(words) || !this->rooms[roomName].addLock(direction, item)) {
        return false;
    }

    // the key is checked after loading
    this->keyNames.insert(item);

    // the exit has its lock
    return true;
}

bool World::readGuard(std::istream &words, const std::string &roomName)
{
    // a guard must name one item, and the room must have no character
    std::string item;
    words >> item;
    if (item.empty() || !isAtEnd(words) || this->characters.count(roomName) != 0) {
        return false;
    }

    // the item is checked after loading, like a key
    this->keyNames.insert(item);

    // create the guard
    this->characters[roomName].reset(new Guard::Guard(item));

    // the room has its guard
    return true;
}

bool World::readMerchant(std::istream &words, const std::string &roomName)
{
    // the line must have no other word, and the room no character
    if (!isAtEnd(words) || this->characters.count(roomName) != 0) {
        return false;
    }

    // create the merchant
    this->characters[roomName].reset(new Merchant::Merchant());

    // the room has its merchant
    return true;
}

} // namespace text_game::World
