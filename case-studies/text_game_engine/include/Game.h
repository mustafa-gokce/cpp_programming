#ifndef TEXT_GAME_GAME_H
#define TEXT_GAME_GAME_H

#include <istream>
#include <set>
#include <string>

#include "../include/World.h"

namespace text_game::Game {

class Game final
{
public:
    /*
     * The world and the player in it.
     * A new game has no world.
     */
    Game();
    ~Game();

    // delete copy constructor and copy assignment operator
    Game(const Game &) = delete;
    Game &operator=(const Game &) = delete;

    // delete move constructor and move assignment operator
    Game(Game &&) = delete;
    Game &operator=(Game &&) = delete;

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
     * Get whether the player has typed quit.
     */
    [[nodiscard]] bool getFinished() const;

    /*
     * Get the name of a room that is missing.
     * The text is empty when load found none.
     */
    [[nodiscard]] std::string getMissingRoomName() const;

private:
    /*
     * Get the description of the room of the player.
     */
    [[nodiscard]] std::string getRoomDescription() const;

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
     * Get the sentence that names the items of the player.
     */
    [[nodiscard]] std::string getInventoryText() const;

    /*
     * Let the character in the room answer the player.
     */
    [[nodiscard]] std::string talk();

private:
    World::World world;              // world with all rooms
    std::string roomName;            // name of the room of the player
    std::string missingName;         // name of a room that is missing
    std::set<std::string> inventory; // items of the player
    bool finished;                   // true when the player has typed quit
};

} // namespace text_game::Game

#endif // TEXT_GAME_GAME_H
