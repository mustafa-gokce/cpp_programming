#include <algorithm>
#include <cstddef>
#include <sstream>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../include/World.h"

using namespace text_game;

class TestWorld
{
public:
    /*
     * World test fixture.
     * The world is empty.
     */
    TestWorld()
        : world()
    {}

    // delete copy and move operators
    TestWorld(const TestWorld &) = delete;
    TestWorld &operator=(const TestWorld &) = delete;
    TestWorld(TestWorld &&) = delete;
    TestWorld &operator=(TestWorld &&) = delete;

protected:
    /*
     * Load the world from a text, as from a file.
     */
    [[nodiscard]] bool load(const std::string &text)
    {
        // the world reads from a stream
        std::istringstream input(text);
        const bool loaded = this->world.load(input);

        // expose whether the world is right
        return loaded;
    }

protected:
    World::World world; // empty world
};

TEST_CASE_METHOD(TestWorld, "A keyword gives its type", "[World][testType]")
{
    REQUIRE(World::toKeywordType("room") == World::KeywordType::ROOM);
    REQUIRE(World::toKeywordType("text") == World::KeywordType::TEXT);
    REQUIRE(World::toKeywordType("exit") == World::KeywordType::EXIT);
    REQUIRE(World::toKeywordType("item") == World::KeywordType::ITEM);
    REQUIRE(World::toKeywordType("lock") == World::KeywordType::LOCK);
    REQUIRE(World::toKeywordType("guard") == World::KeywordType::GUARD);
    REQUIRE(World::toKeywordType("merchant") == World::KeywordType::MERCHANT);
    REQUIRE(World::toKeywordType("goal") == World::KeywordType::GOAL);
}

TEST_CASE_METHOD(TestWorld, "Any other text gives UNKNOWN", "[World][testType]")
{
    REQUIRE(World::toKeywordType("door") == World::KeywordType::UNKNOWN);
    REQUIRE(World::toKeywordType("ROOM") == World::KeywordType::UNKNOWN);
    REQUIRE(World::toKeywordType(" room") == World::KeywordType::UNKNOWN);
    REQUIRE(World::toKeywordType("") == World::KeywordType::UNKNOWN);
}

TEST_CASE_METHOD(TestWorld, "A world text gives its rooms", "[World][testLoad]")
{
    // two rooms with one exit
    REQUIRE(load("room hall\ntext A dry hall.\nexit north cellar\n\n"
                 "room cellar\ntext A cold cellar.\n"));
    REQUIRE(world.getRoomCount() == static_cast<std::size_t>(2));
    REQUIRE(world.getStartName() == "hall");

    // the hall has what its lines say
    const Room::Room *hall = world.getRoomWithName("hall");
    REQUIRE_FALSE(hall == nullptr);
    REQUIRE(hall->getText() == "A dry hall.");
    REQUIRE(hall->getRoomNameWithDirection("north") == "cellar");
}

TEST_CASE_METHOD(TestWorld, "An unknown room gives nullptr", "[World][testRoom]")
{
    REQUIRE(load("room hall\ntext A dry hall.\n"));
    REQUIRE(world.getRoomWithName("attic") == nullptr);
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
    // the item line follows the lines of the hall
    REQUIRE(load("room hall\ntext A.\nitem key\n"));

    // the hall has what its lines say
    const Room::Room *hall = world.getRoomWithName("hall");
    REQUIRE_FALSE(hall == nullptr);
    REQUIRE(hall->getItemList() == "key");
}

TEST_CASE_METHOD(TestWorld, "A lock names its key", "[World][testLock]")
{
    // the key may lie in a later room
    REQUIRE(load("room hall\ntext A.\nexit north cellar\nlock north key\n"
                 "room cellar\ntext B.\nitem key\n"));

    // the hall has what its lines say
    const Room::Room *hall = world.getRoomWithName("hall");
    REQUIRE_FALSE(hall == nullptr);
    REQUIRE(hall->getKeyNameWithDirection("north") == "key");
}

TEST_CASE_METHOD(TestWorld, "A line creates its character", "[World][testCharacter]")
{
    // a guard, a merchant and an empty room
    REQUIRE(load("room hall\ntext A.\nguard lamp\nitem lamp\n"
                 "room cellar\ntext B.\nmerchant\n"
                 "room attic\ntext C.\n"));

    // the guard stands in the hall
    const GenericCharacter::GenericCharacter *guard = world.getCharacterWithRoomName("hall");
    REQUIRE_FALSE(guard == nullptr);
    REQUIRE(guard->getName() == "Guard");

    // the merchant stands in the cellar
    const GenericCharacter::GenericCharacter *merchant = world.getCharacterWithRoomName("cellar");
    REQUIRE_FALSE(merchant == nullptr);
    REQUIRE(merchant->getName() == "Merchant");

    // nobody stands in the attic
    REQUIRE(world.getCharacterWithRoomName("attic") == nullptr);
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
    static const std::vector<std::string> mistakes = {
        "",                                              // no room
        "room hall\nroom cellar\ntext A.\n",             // no text
        "room\ntext A.\n",                               // no name
        "room dry hall\ntext A.\n",                      // two words
        "text A.\nroom hall\ntext B.\n",                 // no room above
        "room hall\ntext A.\nroom hall\nexit up hall\n", // room twice
        "room hall\ntext A.\ntext B.\n",                 // text twice
        "room hall\ntext A.\nexit north\n",              // no target
        "room hall\ntext A.\nexit north old cellar\n",   // two words
        "room hall\ntext A.\ndoor north cellar\n",       // unknown
        "room hall\ntext A.\nitem\n",                    // no item
        "room hall\ntext A.\nitem old key\n",            // two words
        "room a\ntext A.\nitem key\n"
        "room b\ntext B.\nitem key\n",                     // item twice
        "room hall\ntext A.\nitem key\nlock north key\n",  // no exit
        "room hall\ntext A.\nexit up hall\nlock up key\n", // no such item
        "room hall\ntext A.\nexit up hall\nlock up\n",     // no key
        "room hall\ntext A.\nitem key\nexit up hall\n"
        "lock up key now\n",                               // three words
        "room hall\ntext A.\nguard\n",                     // no item
        "room hall\ntext A.\nguard lamp\n",                // no such item
        "room hall\ntext A.\nitem a\nguard a b\n",         // two words
        "room hall\ntext A.\nmerchant Bo\n",               // a word
        "room hall\ntext A.\nmerchant\nmerchant\n",        // two
        "guard lamp\nroom hall\ntext A.\nitem lamp\n",     // no room above
        "room hall\ntext A.\nitem a\nmerchant\nguard a\n", // two characters
        "goal\nroom hall\ntext A.\n",                      // no name
        "goal a b\nroom a\ntext A.\n",                     // two words
        "goal a\ngoal a\nroom a\ntext A.\n",               // goal twice
    };

    // a new world for each of them
    std::for_each(mistakes.cbegin(), mistakes.cend(), [](const std::string &mistake) {
        CAPTURE(mistake);
        std::istringstream input(mistake);
        World::World anotherWorld;
        REQUIRE_FALSE(anotherWorld.load(input));
    });
}
