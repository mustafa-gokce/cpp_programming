#include <catch2/catch_all.hpp>

#include <sstream>
#include <string>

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
                                 "room cellar\ntext A cold cellar.\nexit south hall\nitem key\n");
        REQUIRE(game.load(input));
    }

public:
    text_game::Game::Game game; // new for each test
};

// a game in which one exit is locked
class TestLock
{
public:
    /*
     * Put the key into the hall, beside the locked exit.
     */
    TestLock()
        : game()
    {
        std::istringstream input("room hall\ntext A dry hall.\nexit north cellar\n"
                                 "item key\nlock north key\n"
                                 "room cellar\ntext A cold cellar.\n");
        REQUIRE(game.load(input));
    }

public:
    text_game::Game::Game game; // new for each test
};

// a game with a guard who looks for a lamp
class TestTalk
{
public:
    /*
     * Put the guard and the lamp into the hall.
     */
    TestTalk()
        : game()
    {
        std::istringstream input("room hall\ntext A dry hall.\nitem lamp\nguard lamp\n"
                                 "exit north cellar\n"
                                 "room cellar\ntext A cold cellar.\n");
        REQUIRE(game.load(input));
    }

public:
    text_game::Game::Game game; // new for each test
};

// a game like data/cellar.txt, with a goal
class TestGoal
{
public:
    /*
     * The goal is the cellar, behind a locked exit.
     */
    TestGoal()
        : game()
    {
        std::istringstream input("goal cellar\n"
                                 "room hall\ntext A dry hall.\nexit north cellar\n"
                                 "item key\nlock north key\n"
                                 "item lamp\nguard lamp\n"
                                 "room cellar\ntext A cold cellar.\n");
        REQUIRE(game.load(input));
    }

public:
    text_game::Game::Game game; // new for each test
};

TEST_CASE_METHOD(TestGoal, "A whole game reaches the goal", "[Game][testGoal]")
{
    REQUIRE(game.execute("talk") == "Guard: I am looking for the lamp.");
    REQUIRE(game.execute("take lamp") == "You take the lamp.");
    REQUIRE(game.execute("talk") == "Guard: Good, you have the lamp.");
    REQUIRE(game.execute("go north") == "The way north is locked.");
    REQUIRE(game.execute("take key") == "You take the key.");
    const std::string arrival = "A cold cellar.\nExits: none\nYou have reached the goal.";
    REQUIRE(game.execute("go north") == arrival);
}

TEST_CASE_METHOD(TestTalk, "The guard answers by the inventory", "[Game][testTalk]")
{
    REQUIRE(game.execute("talk") == "Guard: I am looking for the lamp.");
    REQUIRE(game.execute("take lamp") == "You take the lamp.");
    REQUIRE(game.execute("talk") == "Guard: Good, you have the lamp.");
}

TEST_CASE_METHOD(TestTalk, "In an empty room nobody answers", "[Game][testTalk]")
{
    REQUIRE(game.execute("go north") == "A cold cellar.\nExits: none");
    REQUIRE(game.execute("talk") == "There is nobody here.");
}

TEST_CASE_METHOD(TestLock, "Without the key the exit stays locked", "[Game][testLock]")
{
    REQUIRE(game.execute("go north") == "The way north is locked.");
    REQUIRE(game.execute("look") == "A dry hall.\nExits: north\nItems: key");
}

TEST_CASE_METHOD(TestLock, "With the key the player passes", "[Game][testLock]")
{
    REQUIRE(game.execute("take key") == "You take the key.");
    REQUIRE(game.execute("go north") == "A cold cellar.\nExits: none");
}

TEST_CASE_METHOD(TestGame, "Help names every command", "[Game][testHelp]")
{
    REQUIRE(game.execute("help") == "Commands: drop, go, help, inventory, look, quit, take, talk");
}

TEST_CASE_METHOD(TestGame, "Look describes the first room", "[Game][testLook]")
{
    REQUIRE(game.execute("look") == "A dry hall.\nExits: north");
}

TEST_CASE_METHOD(TestGame, "A wrong command is not understood", "[Game][testUnknown]")
{
    REQUIRE(game.execute("dance") == "I do not understand that.");
    REQUIRE(game.execute("") == "I do not understand that.");
    REQUIRE(game.execute("look north") == "I do not understand that.");
    REQUIRE(game.execute("inventory now") == "I do not understand that.");
    REQUIRE(game.execute("help me") == "I do not understand that.");
    REQUIRE(game.execute("talk guard") == "I do not understand that.");
}

TEST_CASE_METHOD(TestGame, "Go leads to another room and back", "[Game][testGo]")
{
    REQUIRE(game.execute("go north") == "A cold cellar.\nExits: south\nItems: key");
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

TEST_CASE_METHOD(TestGame, "Take moves an item to the player", "[Game][testTake]")
{
    REQUIRE(game.execute("go north") == "A cold cellar.\nExits: south\nItems: key");
    REQUIRE(game.execute("take key") == "You take the key.");
    REQUIRE(game.execute("inventory") == "You have: key");
    REQUIRE(game.execute("look") == "A cold cellar.\nExits: south");
}

TEST_CASE_METHOD(TestGame, "Drop moves an item into the room", "[Game][testDrop]")
{
    REQUIRE(game.execute("go north") == "A cold cellar.\nExits: south\nItems: key");
    REQUIRE(game.execute("take key") == "You take the key.");
    REQUIRE(game.execute("go south") == "A dry hall.\nExits: north");
    REQUIRE(game.execute("drop key") == "You drop the key.");
    REQUIRE(game.execute("look") == "A dry hall.\nExits: north\nItems: key");
    REQUIRE(game.execute("inventory") == "You have nothing.");
}

TEST_CASE_METHOD(TestGame, "A missing item changes nothing", "[Game][testTake]")
{
    REQUIRE(game.execute("take key") == "There is no key here.");
    REQUIRE(game.execute("drop key") == "You have no key.");
    REQUIRE(game.execute("inventory") == "You have nothing.");
}

TEST_CASE_METHOD(TestGame, "Take and drop need an item", "[Game][testTake]")
{
    REQUIRE(game.execute("take") == "Take what?");
    REQUIRE(game.execute("drop") == "Drop what?");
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
