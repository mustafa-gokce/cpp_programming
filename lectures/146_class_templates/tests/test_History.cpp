#include <string>

#include <catch2/catch_all.hpp>

#include "../include/History.h"

class TestHistory
{
public:
    /*
     * History test fixture.
     * It has one history with a number and one with a text.
     */
    TestHistory()
        : testQuantity(1)
        , testTitle("Draft")
    {}

    // delete copy and move operators
    TestHistory(const TestHistory &) = delete;
    TestHistory &operator=(const TestHistory &) = delete;
    TestHistory(TestHistory &&) = delete;
    TestHistory &operator=(TestHistory &&) = delete;

protected:
    history::History::History<int> testQuantity;      // number that starts at 1
    history::History::History<std::string> testTitle; // text that starts as "Draft"
};

TEST_CASE_METHOD(TestHistory, "Undo goes back one change", "[History][testUndo]")
{
    testQuantity.setValue(2);
    testQuantity.setValue(5);
    REQUIRE(testQuantity.getValue() == 5);
    REQUIRE(testQuantity.undo());
    REQUIRE(testQuantity.getValue() == 2);
    REQUIRE(testQuantity.undo());
    REQUIRE(testQuantity.getValue() == 1);
}

TEST_CASE_METHOD(TestHistory, "Undo without a change fails", "[History][testEmpty]")
{
    REQUIRE_FALSE(testQuantity.undo());
    REQUIRE(testQuantity.getValue() == 1);
}

TEST_CASE_METHOD(TestHistory, "A std::string is set and undone", "[History][testString]")
{
    testTitle.setValue("Report");
    REQUIRE(testTitle.getValue() == "Report");
    REQUIRE(testTitle.undo());
    REQUIRE(testTitle.getValue() == "Draft");
}
