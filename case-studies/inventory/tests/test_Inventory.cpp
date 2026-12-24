#include <string>
#include <vector>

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
    REQUIRE(inventory.setItem("glue", limit, limit));
}

TEST_CASE_METHOD(TestInventory, "The largest gap comes first", "[Inventory][testLow]")
{
    REQUIRE(inventory.setItem("glue", 90, 95));
    REQUIRE(inventory.setItem("nails", 50, 50));
    REQUIRE(inventory.setItem("tape", 0, 10));
    const std::vector<std::string> names = {"tape", "glue"};
    REQUIRE(inventory.getLowNames() == names);
}

TEST_CASE_METHOD(TestInventory, "For equal gaps the name decides", "[Inventory][testLow]")
{
    REQUIRE(inventory.setItem("tape", 0, 5));
    REQUIRE(inventory.setItem("glue", 90, 95));
    const std::vector<std::string> names = {"glue", "tape"};
    REQUIRE(inventory.getLowNames() == names);
}

TEST_CASE_METHOD(TestInventory, "A wrong item is not stored", "[Inventory][testSet]")
{
    // the largest number that is allowed
    static constexpr int limit = inventory::Settings::MAXIMUM_QUANTITY;

    // each call has one wrong value
    REQUIRE_FALSE(inventory.setItem("", 1, 1));
    REQUIRE_FALSE(inventory.setItem("glue", -1, 0));
    REQUIRE_FALSE(inventory.setItem("glue", limit + 1, 0));
    REQUIRE_FALSE(inventory.setItem("glue", 0, -1));
    REQUIRE_FALSE(inventory.setItem("glue", 0, limit + 1));
    REQUIRE(inventory.getItems().size() == static_cast<std::size_t>(1));
}

TEST_CASE_METHOD(TestInventory, "A name that breaks a line is refused", "[Inventory][testName]")
{
    REQUIRE_FALSE(inventory.add("nuts;bolts", 1));
    REQUIRE_FALSE(inventory.setItem("nuts\nbolts", 1, 1));
    REQUIRE(inventory.getItems().size() == static_cast<std::size_t>(1));
}
