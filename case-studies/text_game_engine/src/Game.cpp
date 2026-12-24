#include "../include/Game.h"

#include "../include/Command.h"

namespace text_game::Game {

static const std::string NowhereText = "You are nowhere."; // answer without a loaded world

Game::Game()
    : world()
    , roomName()
    , missingName()
    , inventory()
    , finished(false)
{}

Game::~Game() = default;

bool Game::load(std::istream &input)
{
    // world must be right, it reads itself and is never copied
    if (!this->world.load(input)) {
        return false;
    }

    // every exit must lead to a room
    this->missingName = this->world.getMissingRoomName();
    if (!this->missingName.empty()) {
        return false;
    }

    // the player starts in the first room
    this->roomName = this->world.getStartName();

    // the game can begin
    return true;
}

std::string Game::execute(const std::string &line)
{
    // understand the line first
    const Command::Command command = Command::parseCommand(line);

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

    // these commands take no second word
    if (command.type == Command::CommandType::LOOK && command.word.empty()) {
        return this->getRoomDescription();
    }
    if (command.type == Command::CommandType::INVENTORY && command.word.empty()) {
        return this->getInventoryText();
    }
    if (command.type == Command::CommandType::QUIT && command.word.empty()) {
        this->finished = true;
        return "Goodbye.";
    }

    // no command fits
    return "I do not understand that.";
}

bool Game::getFinished() const
{
    // expose whether the game is over
    return this->finished;
}

std::string Game::getMissingRoomName() const
{
    // expose the missing name
    return this->missingName;
}

std::string Game::getRoomDescription() const
{
    // room must exist, without a loaded world there is none
    const Room::Room *room = this->world.getRoomWithName(this->roomName);
    if (room == nullptr) {
        return NowhereText;
    }

    // a room can be without a way out
    const std::string directions = room->getDirections();
    const std::string exits = directions.empty() ? "none" : directions;

    // text and exits are always there
    std::string answer = room->getText() + "\nExits: " + exits;

    // items are named only where some lie
    const std::string items = room->getItemList();
    if (!items.empty()) {
        answer += "\nItems: " + items;
    }

    // expose the description
    return answer;
}

std::string Game::go(const std::string &direction)
{
    // direction must not be empty, go alone names none
    if (direction.empty()) {
        return "Go where?";
    }

    // room must exist, without a loaded world there is none
    const Room::Room *room = this->world.getRoomWithName(this->roomName);
    if (room == nullptr) {
        return NowhereText;
    }

    // exit must exist, without it the player stays
    const std::string nextName = room->getRoomNameWithDirection(direction);
    if (nextName.empty()) {
        return "You cannot go " + direction + ".";
    }

    // move to the new room
    this->roomName = nextName;

    // expose the description of the new room
    return this->getRoomDescription();
}

std::string Game::take(const std::string &item)
{
    // item must not be empty, take alone names none
    if (item.empty()) {
        return "Take what?";
    }

    // room must exist, without a loaded world there is none
    Room::Room *room = this->world.getRoomToChangeWithName(this->roomName);
    if (room == nullptr) {
        return NowhereText;
    }

    // item must leave the room, only then the player gets it
    if (!room->removeItem(item)) {
        return "There is no " + item + " here.";
    }

    // the item goes into the inventory
    this->inventory.insert(item);

    // tell the player what happened
    return "You take the " + item + ".";
}

std::string Game::drop(const std::string &item)
{
    // item must not be empty, drop alone names none
    if (item.empty()) {
        return "Drop what?";
    }

    // item must be in the inventory
    if (this->inventory.count(item) == 0) {
        return "You have no " + item + ".";
    }

    // room must exist, without a loaded world there is none
    Room::Room *room = this->world.getRoomToChangeWithName(this->roomName);
    if (room == nullptr) {
        return NowhereText;
    }

    // room must take the item first, so it cannot get lost
    if (!room->addItem(item)) {
        return "There is already a " + item + " here.";
    }

    // the item leaves the inventory
    this->inventory.erase(item);

    // tell the player what happened
    return "You drop the " + item + ".";
}

std::string Game::getInventoryText() const
{
    // inventory must not be empty, otherwise there is nothing to name
    if (this->inventory.empty()) {
        return "You have nothing.";
    }

    // expose the names of the items
    return "You have: " + Room::joinNames(this->inventory);
}

} // namespace text_game::Game
