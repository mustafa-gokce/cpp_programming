#include <catch2/catch_all.hpp>

#include <algorithm>
#include <cstddef>
#include <sstream>
#include <string>
#include <vector>

#include "../include/World.h"

// what every test of a world needs
class TestWorld
{
public:
    /*
     * Start with an empty world.
     */
    TestWorld()
        : world()
    {}

    /*
     * Load the world from a text, as from a file.
     */
    [[nodiscard]] bool load(const std::string &text)
    {
        std::istringstream input(text);
        return world.load(input);
    }

public:
    text_game::World::World world; // new for each test
};

TEST_CASE_METHOD(TestWorld, "A world text gives its rooms", "[World][testLoad]")
{
    REQUIRE(load("room hall\ntext A dry hall.\nexit north cellar\n\n"
                 "room cellar\ntext A cold cellar.\n"));
    REQUIRE(world.getRoomCount() == static_cast<std::size_t>(2));
    REQUIRE(world.getStartName() == "hall");

    const text_game::Room::Room *hall = world.getRoom("hall");
    REQUIRE_FALSE(hall == nullptr);
    REQUIRE(hall->getText() == "A dry hall.");
    REQUIRE(hall->getNextRoomName("north") == "cellar");
}

TEST_CASE_METHOD(TestWorld, "An unknown room gives nullptr", "[World][testRoom]")
{
    REQUIRE(load("room hall\ntext A dry hall.\n"));
    REQUIRE(world.getRoom("attic") == nullptr);
}

TEST_CASE_METHOD(TestWorld, "An exit to a later room is found", "[World][testExit]")
{
    REQUIRE(load("room hall\ntext A.\nexit north cellar\n"
                 "room cellar\ntext B.\n"));
    REQUIRE(world.getMissingRoomName().empty());
}

TEST_CASE_METHOD(TestWorld, "An exit without a room is named", "[World][testMissing]")
{
    REQUIRE(load("room hall\ntext A.\nexit up attic\n"));
    REQUIRE(world.getMissingRoomName() == "attic");
}

TEST_CASE_METHOD(TestWorld, "An item lies in the room above it", "[World][testItem]")
{
    REQUIRE(load("room hall\ntext A.\nitem key\n"));

    const text_game::Room::Room *hall = world.getRoom("hall");
    REQUIRE_FALSE(hall == nullptr);
    REQUIRE(hall->getItemList() == "key");
}

TEST_CASE_METHOD(TestWorld, "A lock names its key", "[World][testLock]")
{
    // the key may lie in a later room
    REQUIRE(load("room hall\ntext A.\nexit north cellar\nlock north key\n"
                 "room cellar\ntext B.\nitem key\n"));

    const text_game::Room::Room *hall = world.getRoom("hall");
    REQUIRE_FALSE(hall == nullptr);
    REQUIRE(hall->getKeyName("north") == "key");
}

TEST_CASE_METHOD(TestWorld, "A line creates its character", "[World][testCharacter]")
{
    REQUIRE(load("room hall\ntext A.\nguard lamp\nitem lamp\n"
                 "room cellar\ntext B.\nmerchant\n"
                 "room attic\ntext C.\n"));

    text_game::Character::Character *guard = world.getCharacter("hall");
    REQUIRE_FALSE(guard == nullptr);
    REQUIRE(guard->getName() == "Guard");

    text_game::Character::Character *merchant = world.getCharacter("cellar");
    REQUIRE_FALSE(merchant == nullptr);
    REQUIRE(merchant->getName() == "Merchant");

    REQUIRE(world.getCharacter("attic") == nullptr);
}

TEST_CASE_METHOD(TestWorld, "A goal without a room is named", "[World][testGoal]")
{
    REQUIRE(load("goal attic\nroom hall\ntext A.\n"));
    REQUIRE(world.getGoalName() == "attic");
    REQUIRE(world.getMissingRoomName() == "attic");
}

TEST_CASE_METHOD(TestWorld, "A wrong world is refused", "[World][testRefuse]")
{
    // each text has one mistake
    const std::vector<std::string> mistakes = {
        "",                                            // no room
        "room hall\n",                                 // no text
        "room\ntext A.\n",                             // no name
        "room dry hall\ntext A.\n",                    // two words
        "text A.\n",                                   // no room above
        "room hall\ntext A.\nroom hall\ntext B.\n",    // room twice
        "room hall\ntext A.\ntext B.\n",               // text twice
        "room hall\ntext A.\nexit north\n",            // no target
        "room hall\ntext A.\nexit north old cellar\n", // two words
        "room hall\ntext A.\ndoor north cellar\n",     // unknown
        "room hall\ntext A.\nitem\n",                  // no item
        "room hall\ntext A.\nitem old key\n",          // two words
        "room a\ntext A.\nitem key\n"
        "room b\ntext B.\nitem key\n",                     // item twice
        "room hall\ntext A.\nitem key\nlock north key\n",  // no exit
        "room hall\ntext A.\nexit up hall\nlock up key\n", // no such item
        "room hall\ntext A.\nexit up hall\nlock up\n",     // no key
        "room hall\ntext A.\nitem key\nexit up hall\n"
        "lock up key now\n",                        // three words
        "room hall\ntext A.\nguard\n",              // no item
        "room hall\ntext A.\nguard lamp\n",         // no such item
        "room hall\ntext A.\nitem a\nguard a b\n",  // two words
        "room hall\ntext A.\nmerchant Bo\n",        // a word
        "room hall\ntext A.\nmerchant\nmerchant\n", // two
        "guard lamp\n",                             // no room above
        "room hall\ntext A.\nitem a\nmerchant\n"
        "guard a\n",                         // two characters
        "goal\nroom hall\ntext A.\n",        // no name
        "goal a b\nroom a\ntext A.\n",       // two words
        "goal a\ngoal a\nroom a\ntext A.\n", // goal twice
    };

    // a new world for each of them
    std::for_each(mistakes.begin(), mistakes.end(), [](const std::string &mistake) {
        TestWorld fresh;
        REQUIRE_FALSE(fresh.load(mistake));
    });
}
