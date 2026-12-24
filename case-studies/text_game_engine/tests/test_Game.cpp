#include <sstream>
#include <string>

#include <catch2/catch_all.hpp>

#include "../include/Game.h"

using namespace text_game;

class GenericTestGame
{
public:
    /*
     * Game test fixture.
     * The game has a world that is read from a text.
     */
    explicit GenericTestGame(const std::string &worldAsString)
        : game()
    {
        std::istringstream input(worldAsString);
        REQUIRE(this->game.load(input));
    }

    // delete copy and move operators
    GenericTestGame(const GenericTestGame &) = delete;
    GenericTestGame &operator=(const GenericTestGame &) = delete;
    GenericTestGame(GenericTestGame &&) = delete;
    GenericTestGame &operator=(GenericTestGame &&) = delete;

protected:
    Game::Game game; // game with its world
};

class TestGame : public GenericTestGame
{
public:
    /*
     * Game test fixture.
     * The small world has two rooms.
     */
    TestGame()
        : GenericTestGame("room hall\ntext A dry hall.\nexit north cellar\n"
                          "room cellar\ntext A cold cellar.\nexit south hall\nitem key\n")
    {}
};

class TestLock : public GenericTestGame
{
public:
    /*
     * Lock test fixture.
     * The key lies in the hall, beside the locked exit.
     */
    TestLock()
        : GenericTestGame("room hall\ntext A dry hall.\nexit north cellar\n"
                          "item key\nlock north key\n"
                          "room cellar\ntext A cold cellar.\n")
    {}
};

class TestTalk : public GenericTestGame
{
public:
    /*
     * Talk test fixture.
     * The guard and the lamp are in the hall.
     */
    TestTalk()
        : GenericTestGame("room hall\ntext A dry hall.\nitem lamp\nguard lamp\n"
                          "exit north cellar\n"
                          "room cellar\ntext A cold cellar.\n")
    {}
};

class TestGoal : public GenericTestGame
{
public:
    /*
     * Goal test fixture.
     * The goal is the cellar, behind a locked exit.
     */
    TestGoal()
        : GenericTestGame("goal cellar\n"
                          "room hall\ntext A dry hall.\nexit north cellar\n"
                          "item key\nlock north key\n"
                          "item lamp\nguard lamp\n"
                          "room cellar\ntext A cold cellar.\n")
    {}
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
    // the commands are sorted from A to Z
    const std::string answer = game.execute("help");
    const std::string commands = "Commands: drop, go, help, inventory, look, quit, take, talk";
    REQUIRE(answer.substr(0, commands.length()) == commands);

    // the type of a wrong line is no command
    REQUIRE(answer.find("unknown") == std::string::npos);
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

TEST_CASE_METHOD(TestGame, "A wrong world is refused", "[Game][testLoad]")
{
    std::istringstream input("room hall\n");
    Game::Game broken;
    REQUIRE_FALSE(broken.load(input));
    REQUIRE(broken.getMissingRoomName().empty());
}

TEST_CASE_METHOD(TestGame, "An exit to a missing room is refused", "[Game][testLoad]")
{
    std::istringstream input("room hall\ntext A.\nexit up attic\n");
    Game::Game broken;
    REQUIRE_FALSE(broken.load(input));
    REQUIRE(broken.getMissingRoomName() == "attic");
    REQUIRE(broken.execute("look") == "You are nowhere.");
}
