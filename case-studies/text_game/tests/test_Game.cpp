#include <catch2/catch_all.hpp>

#include <sstream>

#include "../include/Game.h"

// a game with a small world of two rooms
class TestGame
{
public:
    /*
     * Load the world from a text, as from a file.
     */
    TestGame()
        : game()
    {
        std::istringstream input("room hall\ntext A dry hall.\nexit north cellar\n"
                                 "room cellar\ntext A cold cellar.\nexit south hall\n");
        REQUIRE(game.load(input));
    }

public:
    text_game::Game::Game game; // new for each test
};

TEST_CASE_METHOD(TestGame, "Look describes the first room", "[Game][testLook]")
{
    REQUIRE(game.execute("look") == "A dry hall.\nExits: north");
}

TEST_CASE_METHOD(TestGame, "A wrong command is not understood", "[Game][testUnknown]")
{
    REQUIRE(game.execute("dance") == "I do not understand that.");
    REQUIRE(game.execute("") == "I do not understand that.");
    REQUIRE(game.execute("look north") == "I do not understand that.");
}

TEST_CASE_METHOD(TestGame, "Go leads to another room and back", "[Game][testGo]")
{
    REQUIRE(game.execute("go north") == "A cold cellar.\nExits: south");
    REQUIRE(game.execute("go south") == "A dry hall.\nExits: north");
}

TEST_CASE_METHOD(TestGame, "Without an exit the player stays", "[Game][testGo]")
{
    REQUIRE(game.execute("go up") == "You cannot go up.");
    REQUIRE(game.execute("look") == "A dry hall.\nExits: north");
}

TEST_CASE_METHOD(TestGame, "Go without a direction moves nobody", "[Game][testGo]")
{
    REQUIRE(game.execute("go") == "Go where?");
    REQUIRE(game.execute("look") == "A dry hall.\nExits: north");
}

TEST_CASE_METHOD(TestGame, "Quit ends the game", "[Game][testQuit]")
{
    REQUIRE_FALSE(game.getFinished());
    REQUIRE(game.execute("quit") == "Goodbye.");
    REQUIRE(game.getFinished());
}

TEST_CASE_METHOD(TestGame, "An exit to a missing room is refused", "[Game][testLoad]")
{
    std::istringstream input("room hall\ntext A.\nexit up attic\n");
    text_game::Game::Game broken;

    REQUIRE_FALSE(broken.load(input));
    REQUIRE(broken.getMissingRoomName() == "attic");
    REQUIRE(broken.execute("look") == "You are nowhere.");
}
