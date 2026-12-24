#include <sstream>

#include <catch2/catch_all.hpp>

#include "../include/Storage.h"

class TestStorage
{
public:
    /*
     * Storage test fixture.
     * The inventory and the text are empty.
     */
    TestStorage()
        : inventory()
        , output()
    {}

public:
    inventory::Inventory::Inventory inventory; // empty inventory
    std::ostringstream output;                 // empty text in memory
};

TEST_CASE_METHOD(TestStorage, "An item becomes a line of three parts", "[Storage][testWrite]")
{
    // write one item as text
    REQUIRE(inventory.setItem("screws", 120, 50));
    inventory::Storage::write(output, inventory);
    REQUIRE(output.str() == "screws;120;50\n");
}

TEST_CASE_METHOD(TestStorage, "The lines are sorted by name", "[Storage][testOrder]")
{
    REQUIRE(inventory.setItem("wood glue", 2, 4));
    REQUIRE(inventory.setItem("nails", 0, 0));
    inventory::Storage::write(output, inventory);
    REQUIRE(output.str() == "nails;0;0\nwood glue;2;4\n");
}
