#include <catch2/catch_all.hpp>

#include "../include/Inventory.h"

// what every test of the inventory needs
class TestInventory
{
public:
    /*
     * Create an inventory with 20 screws.
     */
    TestInventory()
        : inventory()
    {
        REQUIRE(inventory.add("screws", 20));
    }

public:
    inventory::Inventory::Inventory inventory; // new for each test
};

TEST_CASE_METHOD(TestInventory, "Adding again raises the quantity", "[Inventory][testAdd]")
{
    REQUIRE(inventory.add("screws", 5));
    REQUIRE(inventory.getItem("screws").value().quantity == 25);
}

TEST_CASE_METHOD(TestInventory, "All pieces can be taken", "[Inventory][testTake]")
{
    REQUIRE(inventory.take("screws", 20));
    REQUIRE(inventory.getItem("screws").value().quantity == 0);
}

TEST_CASE_METHOD(TestInventory, "Taking more than the stock is refused", "[Inventory][testTake]")
{
    REQUIRE_FALSE(inventory.take("screws", 21));
    REQUIRE(inventory.getItem("screws").value().quantity == 20);
}

TEST_CASE_METHOD(TestInventory, "An unknown name gives no item", "[Inventory][testUnknown]")
{
    REQUIRE_FALSE(inventory.take("glue", 1));
    REQUIRE_FALSE(inventory.getItem("glue").has_value());
}

TEST_CASE_METHOD(TestInventory, "A wrong name or count is refused", "[Inventory][testInput]")
{
    REQUIRE_FALSE(inventory.add("", 1));
    REQUIRE_FALSE(inventory.add("glue", 0));
    REQUIRE_FALSE(inventory.add("screws", -5));
    REQUIRE_FALSE(inventory.take("screws", -5));
    REQUIRE_FALSE(inventory.getItem("glue").has_value());
}

TEST_CASE_METHOD(TestInventory, "The quantity stops at the limit", "[Inventory][testLimit]")
{
    constexpr int LIMIT = inventory::Inventory::MAXIMUM_QUANTITY;

    REQUIRE_FALSE(inventory.add("glue", LIMIT + 1));
    REQUIRE_FALSE(inventory.getItem("glue").has_value());

    REQUIRE_FALSE(inventory.add("screws", LIMIT - 19));
    REQUIRE(inventory.add("screws", LIMIT - 20));
}
