#include <catch2/catch_all.hpp>

#include "../include/Room.h"

// what every test of a room needs
class TestRoom
{
public:
    /*
     * Create a hall with two exits.
     */
    TestRoom()
        : room()
    {
        REQUIRE(room.setText("A dry hall."));
        REQUIRE(room.addExit("north", "cellar"));
        REQUIRE(room.addExit("east", "garden"));
    }

public:
    text_game::Room::Room room; // new for each test
};

TEST_CASE_METHOD(TestRoom, "An empty text is refused", "[Room][testText]")
{
    REQUIRE_FALSE(room.setText(""));
    REQUIRE(room.getText() == "A dry hall.");
}

TEST_CASE_METHOD(TestRoom, "An exit gives the next room", "[Room][testExit]")
{
    REQUIRE(room.getNextRoomName("north") == "cellar");
}

TEST_CASE_METHOD(TestRoom, "No exit gives an empty text", "[Room][testExit]")
{
    REQUIRE(room.getNextRoomName("west").empty());
}

TEST_CASE_METHOD(TestRoom, "Directions are sorted", "[Room][testList]")
{
    REQUIRE(room.getDirections() == "east, north");
}

TEST_CASE_METHOD(TestRoom, "A second exit is refused", "[Room][testRefuse]")
{
    REQUIRE_FALSE(room.addExit("north", "attic"));
    REQUIRE(room.getNextRoomName("north") == "cellar");
}

TEST_CASE_METHOD(TestRoom, "A lock keeps its first key", "[Room][testLock]")
{
    REQUIRE(room.addLock("north", "key"));
    REQUIRE_FALSE(room.addLock("north", "coin"));
    REQUIRE(room.getKeyName("north") == "key");
    REQUIRE(room.getKeyName("east").empty());
}

TEST_CASE_METHOD(TestRoom, "A lock needs an exit and an item", "[Room][testLock]")
{
    REQUIRE_FALSE(room.addLock("west", "key"));
    REQUIRE_FALSE(room.addLock("north", ""));
    REQUIRE(room.getKeyName("north").empty());
}

TEST_CASE_METHOD(TestRoom, "An empty word is refused", "[Room][testRefuse]")
{
    REQUIRE_FALSE(room.addExit("", "attic"));
    REQUIRE_FALSE(room.addExit("up", ""));
    REQUIRE(room.getDirections() == "east, north");
}

TEST_CASE_METHOD(TestRoom, "An item is added only once", "[Room][testItem]")
{
    REQUIRE(room.addItem("key"));
    REQUIRE_FALSE(room.addItem("key"));
    REQUIRE_FALSE(room.addItem(""));
    REQUIRE(room.getItemList() == "key");
}

TEST_CASE_METHOD(TestRoom, "A removed item is gone", "[Room][testItem]")
{
    REQUIRE(room.addItem("key"));
    REQUIRE(room.removeItem("key"));
    REQUIRE_FALSE(room.removeItem("key"));
    REQUIRE(room.getItemList().empty());
}

TEST_CASE_METHOD(TestRoom, "Items are listed from A to Z", "[Room][testList]")
{
    REQUIRE(room.addItem("map"));
    REQUIRE(room.addItem("key"));
    REQUIRE(room.getItemList() == "key, map");
}
