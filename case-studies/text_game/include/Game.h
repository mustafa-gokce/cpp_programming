#ifndef TEXT_GAME_GAME_H
#define TEXT_GAME_GAME_H

#include <istream>
#include <set>
#include <string>

#include "../include/World.h"

namespace text_game::Game {

// the world and the player in it
class Game
{
public:
    /*
     * Start without a world.
     */
    Game();

public:
    /*
     * Read the world and put the player into its first room.
     * A wrong file or a missing room gives false.
     * Call it once.
     */
    [[nodiscard]] bool load(std::istream &input);

    /*
     * Do what a line of the player says.
     * The result is the answer of the game.
     */
    [[nodiscard]] std::string execute(const std::string &line);

    /*
     * Get true after the command quit.
     */
    [[nodiscard]] bool getFinished() const;

    /*
     * Get the name of a room that is missing.
     * The text is empty when load found none.
     */
    [[nodiscard]] std::string getMissingRoomName() const;

private:
    /*
     * Describe the room of the player.
     */
    [[nodiscard]] std::string look() const;

    /*
     * Walk through the exit in a direction.
     * The player moves only when the room has that exit.
     * A locked exit also needs its key in the inventory.
     * In the goal room the answer says so.
     */
    [[nodiscard]] std::string go(const std::string &direction);

    /*
     * Move an item from the room to the player.
     */
    [[nodiscard]] std::string take(const std::string &item);

    /*
     * Move an item from the player to the room.
     */
    [[nodiscard]] std::string drop(const std::string &item);

    /*
     * Name the items of the player.
     */
    [[nodiscard]] std::string listInventory() const;

    /*
     * Let the character in the room answer the player.
     */
    [[nodiscard]] std::string talk();

    /*
     * Name the commands of the game.
     */
    [[nodiscard]] std::string listCommands() const;

private:
    World::World world; // all rooms

    std::string roomName;    // where the player is
    std::string missingName; // named, but not there

    std::set<std::string> inventory; // items of the player

    bool finished; // the player typed quit
};

} // namespace text_game::Game

#endif // TEXT_GAME_GAME_H
