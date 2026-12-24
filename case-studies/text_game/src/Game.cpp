#include "../include/Game.h"

#include <map>

#include "../include/Command.h"

namespace text_game::Game {

Game::Game()
    : world()
    , roomName()
    , missingName()
    , inventory()
    , finished(false)
{}

bool Game::load(std::istream &input)
{
    // the world reads itself, so it is never copied
    if (!this->world.load(input)) {
        return false;
    }

    // every exit and the goal need a room
    this->missingName = this->world.getMissingRoomName();
    if (!this->missingName.empty()) {
        return false;
    }

    this->roomName = this->world.getStartName();
    return true;
}

std::string Game::execute(const std::string &line)
{
    const Command::Command command = Command::parseCommand(line);

    // look takes no second word
    if (command.type == Command::CommandType::LOOK && command.word.empty()) {
        return this->look();
    }

    // the second word of go is the direction
    if (command.type == Command::CommandType::GO) {
        return this->go(command.word);
    }

    // the second word of take and drop is the item
    if (command.type == Command::CommandType::TAKE) {
        return this->take(command.word);
    }
    if (command.type == Command::CommandType::DROP) {
        return this->drop(command.word);
    }

    // inventory takes no second word
    if (command.type == Command::CommandType::INVENTORY && command.word.empty()) {
        return this->listInventory();
    }

    // talk takes no second word
    if (command.type == Command::CommandType::TALK && command.word.empty()) {
        return this->talk();
    }

    // help takes no second word
    if (command.type == Command::CommandType::HELP && command.word.empty()) {
        return this->listCommands();
    }

    // quit takes no second word
    if (command.type == Command::CommandType::QUIT && command.word.empty()) {
        this->finished = true;
        return "Goodbye.";
    }

    return "I do not understand that.";
}

bool Game::getFinished() const
{
    return this->finished;
}

std::string Game::getMissingRoomName() const
{
    return this->missingName;
}

std::string Game::look() const
{
    // without a loaded world there is no room
    const Room::Room *room = this->world.getRoom(this->roomName);
    if (room == nullptr) {
        return "You are nowhere.";
    }

    // a room can be without a way out
    const std::string directions = room->getDirections();
    const std::string exits = directions.empty() ? "none" : directions;

    std::string answer = room->getText() + "\nExits: " + exits;

    // items are named only where some lie
    const std::string items = room->getItemList();
    if (!items.empty()) {
        answer += "\nItems: " + items;
    }

    return answer;
}

std::string Game::go(const std::string &direction)
{
    // go alone names no direction
    if (direction.empty()) {
        return "Go where?";
    }

    // without a loaded world there is no room
    const Room::Room *room = this->world.getRoom(this->roomName);
    if (room == nullptr) {
        return "You are nowhere.";
    }

    // without this exit the player stays
    const std::string nextName = room->getNextRoomName(direction);
    if (nextName.empty()) {
        return "You cannot go " + direction + ".";
    }

    // a locked exit needs its key in the inventory
    const std::string keyName = room->getKeyName(direction);
    if (!keyName.empty() && this->inventory.count(keyName) == 0) {
        return "The way " + direction + " is locked.";
    }

    // move to the new room
    this->roomName = nextName;

    // the goal room adds one sentence
    if (this->roomName == this->world.getGoalName()) {
        return this->look() + "\nYou have reached the goal.";
    }

    return this->look();
}

std::string Game::take(const std::string &item)
{
    // take alone names no item
    if (item.empty()) {
        return "Take what?";
    }

    // without a loaded world there is no room
    Room::Room *room = this->world.getRoomToChange(this->roomName);
    if (room == nullptr) {
        return "You are nowhere.";
    }

    // only an item that leaves the room reaches the player
    if (!room->removeItem(item)) {
        return "There is no " + item + " here.";
    }

    this->inventory.insert(item);
    return "You take the " + item + ".";
}

std::string Game::drop(const std::string &item)
{
    // drop alone names no item
    if (item.empty()) {
        return "Drop what?";
    }

    // the player can drop only what the player has
    if (this->inventory.count(item) == 0) {
        return "You have no " + item + ".";
    }

    // without a loaded world there is no room
    Room::Room *room = this->world.getRoomToChange(this->roomName);
    if (room == nullptr) {
        return "You are nowhere.";
    }

    // the room gets the item first, so it cannot get lost
    if (!room->addItem(item)) {
        return "There is already a " + item + " here.";
    }

    this->inventory.erase(item);
    return "You drop the " + item + ".";
}

std::string Game::listInventory() const
{
    // an empty set gets its own answer
    if (this->inventory.empty()) {
        return "You have nothing.";
    }

    return "You have: " + Room::joinItems(this->inventory);
}

std::string Game::talk()
{
    // the game only borrows the character from the world
    Character::Character *character = this->world.getCharacter(this->roomName);
    if (character == nullptr) {
        return "There is nobody here.";
    }

    // guard or merchant, each answers in its own way
    return character->talk(this->inventory);
}

std::string Game::listCommands() const
{
    // the names come from the same map that reads the commands
    const std::map<std::string, Command::CommandType> types = Command::getCommandTypes();
    std::set<std::string> names;
    for (const auto &[name, type] : types) {
        names.insert(name);
    }

    return "Commands: " + Room::joinItems(names);
}

} // namespace text_game::Game
