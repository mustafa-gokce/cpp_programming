#include "../include/Game.h"

#include "../include/Command.h"

namespace text_game::Game {

static const std::string NowhereText = "You are nowhere."; // answer without a loaded world

Game::Game()
    : world()
    , roomName()
    , missingName()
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

    // these commands take no second word
    if (command.type == Command::CommandType::LOOK && command.word.empty()) {
        return this->getRoomDescription();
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

    // expose the description
    return room->getText() + "\nExits: " + exits;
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

} // namespace text_game::Game
