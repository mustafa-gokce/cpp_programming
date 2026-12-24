#include <catch2/catch_all.hpp>

#include "../include/Inventory.h"
#include "../include/Settings.h"

class TestInventory
{
public:
    /*
     * Inventory test fixture.
     * The inventory has 20 screws.
     */
    TestInventory()
        : inventory()
    {
        REQUIRE(this->inventory.add("screws", 20));
    }

public:
    inventory::Inventory::Inventory inventory; // inventory with 20 screws
};

TEST_CASE_METHOD(TestInventory, "Adding again raises the quantity", "[Inventory][testAdd]")
{
    REQUIRE(inventory.add("screws", 5));
    REQUIRE(inventory.getItemWithName("screws").value().quantity == 25);
}

TEST_CASE_METHOD(TestInventory, "All pieces can be taken", "[Inventory][testTake]")
{
    REQUIRE(inventory.take("screws", 20));
    REQUIRE(inventory.getItemWithName("screws").value().quantity == 0);
}

TEST_CASE_METHOD(TestInventory, "Taking more than the stock is refused", "[Inventory][testTake]")
{
    REQUIRE_FALSE(inventory.take("screws", 21));
    REQUIRE(inventory.getItemWithName("screws").value().quantity == 20);
}

TEST_CASE_METHOD(TestInventory, "An unknown name gives no item", "[Inventory][testUnknown]")
{
    REQUIRE_FALSE(inventory.take("glue", 1));
    REQUIRE_FALSE(inventory.getItemWithName("glue").has_value());
}

TEST_CASE_METHOD(TestInventory, "A wrong name or count is refused", "[Inventory][testInput]")
{
    REQUIRE_FALSE(inventory.add("", 1));
    REQUIRE_FALSE(inventory.add("glue", 0));
    REQUIRE_FALSE(inventory.add("screws", -5));
    REQUIRE_FALSE(inventory.take("screws", 0));
    REQUIRE_FALSE(inventory.take("screws", -5));
    REQUIRE_FALSE(inventory.getItemWithName("glue").has_value());
}

TEST_CASE_METHOD(TestInventory, "The quantity stops at the limit", "[Inventory][testLimit]")
{
    // the largest number that is allowed
    static constexpr int limit = inventory::Settings::MAXIMUM_QUANTITY;

    // one piece too many
    REQUIRE_FALSE(inventory.add("glue", limit + 1));
    REQUIRE_FALSE(inventory.getItemWithName("glue").has_value());

    // the 20 screws in the stock count too, so limit - 19 is one piece too many
    REQUIRE_FALSE(inventory.add("screws", limit - 19));
    REQUIRE(inventory.add("screws", limit - 20));
}

TEST_CASE_METHOD(TestInventory, "The limit itself is allowed", "[Inventory][testLimit]")
{
    static constexpr int limit = inventory::Settings::MAXIMUM_QUANTITY;
    REQUIRE(inventory.add("nails", limit));
}
