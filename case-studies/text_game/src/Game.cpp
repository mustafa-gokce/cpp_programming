#include "../include/Game.h"

#include "../include/Command.h"

namespace text_game::Game {

Game::Game()
    : world()
    , roomName()
    , missingName()
    , finished(false)
{}

bool Game::load(std::istream &input)
{
    // the world reads itself, so it is never copied
    if (!this->world.load(input)) {
        return false;
    }

    // every exit must lead to a room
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

    return room->getText() + "\nExits: " + exits;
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

    // move and describe the new room
    this->roomName = nextName;
    return this->look();
}

} // namespace text_game::Game
