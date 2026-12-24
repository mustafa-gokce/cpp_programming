#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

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

TEST_CASE_METHOD(TestStorage, "Written text can be read again", "[Storage][testRoundTrip]")
{
    // write two items as text
    REQUIRE(inventory.setItem("screws", 120, 50));
    REQUIRE(inventory.setItem("wood glue", 2, 4));
    inventory::Storage::write(output, inventory);

    // read the text into a second inventory
    std::istringstream input(output.str());
    inventory::Inventory::Inventory loaded;
    REQUIRE(inventory::Storage::read(input, loaded) == std::nullopt);

    // written again, it is the same text
    std::ostringstream again;
    inventory::Storage::write(again, loaded);
    REQUIRE(again.str() == output.str());
}

TEST_CASE_METHOD(TestStorage, "The first wrong line gives its number", "[Storage][testBroken]")
{
    std::istringstream input("screws;120;50\nbad;1\nnails;x;0\n");
    REQUIRE(inventory::Storage::read(input, inventory) == 2);
}

TEST_CASE_METHOD(TestStorage, "A fourth part is wrong", "[Storage][testParts]")
{
    std::istringstream input("screws;120;50;7\n");
    REQUIRE(inventory::Storage::read(input, inventory) == 1);
}

TEST_CASE_METHOD(TestStorage, "A name on two lines is wrong", "[Storage][testTwice]")
{
    std::istringstream input("glue;1;0\nglue;5;0\n");
    REQUIRE(inventory::Storage::read(input, inventory) == 2);
}

TEST_CASE_METHOD(TestStorage, "A damaged line is refused", "[Storage][testDamage]")
{
    // one wrong line for each damage
    const std::vector<std::string> lines{
        "",                // empty line
        "screws;120",      // part missing
        "screws;12o;50",   // letter o
        "screws;-5;50",    // minus sign
        "screws,120,50",   // commas
        ";120;50",         // no name
        "screws;120;50;7", // fourth part
        "screws;120;50;",  // ; at the end
    };

    // every line is refused
    std::for_each(lines.cbegin(), lines.cend(), [](const std::string &line) {
        // shows the line when the check fails
        CAPTURE(line);

        // empty again, no name is taken
        inventory::Inventory::Inventory empty;
        REQUIRE_FALSE(inventory::Storage::readItem(line, empty));
    });
}

TEST_CASE_METHOD(TestStorage, "A save replaces the old file", "[Storage][testSave]")
{
    // an old file is there already
    std::ofstream("saved.txt") << "old;1;1\n";
    REQUIRE(inventory.setItem("tape", 3, 0));
    REQUIRE(inventory::Storage::save("saved.txt", inventory));

    // the file holds the new line, the second file is gone
    std::ifstream input("saved.txt");
    std::string line;
    std::getline(input, line);
    REQUIRE(line == "tape;3;0");
    REQUIRE_FALSE(std::filesystem::exists("saved.txt.new"));
}

TEST_CASE_METHOD(TestStorage, "A failed save keeps the old file", "[Storage][testKeep]")
{
    // an old file is there already
    std::ofstream("kept.txt") << "old;1;1\n";

    // a folder with this name, so no new file can be opened
    std::filesystem::create_directory("kept.txt.new");
    REQUIRE_FALSE(inventory::Storage::save("kept.txt", inventory));

    // the old line is still there
    std::ifstream input("kept.txt");
    std::string line;
    std::getline(input, line);
    REQUIRE(line == "old;1;1");
}

TEST_CASE_METHOD(TestStorage, "A failed rename leaves no new file", "[Storage][testRename]")
{
    // a file cannot take the place of a folder
    std::filesystem::create_directory("folder");
    REQUIRE_FALSE(inventory::Storage::save("folder", inventory));
    REQUIRE_FALSE(std::filesystem::exists("folder.new"));
}
