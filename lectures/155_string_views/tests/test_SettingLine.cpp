#include <string>

#include <catch2/catch_all.hpp>

#include "../include/SettingLine.h"

class TestSettingLine
{
public:
    /*
     * Setting line test fixture.
     * The line has blanks at both ends and in the value.
     */
    TestSettingLine()
        : line("  room = living room ")
    {}

    // delete copy and move operators
    TestSettingLine(const TestSettingLine &) = delete;
    TestSettingLine &operator=(const TestSettingLine &) = delete;
    TestSettingLine(TestSettingLine &&) = delete;
    TestSettingLine &operator=(TestSettingLine &&) = delete;

protected:
    const std::string line; // one line of a settings file
};

TEST_CASE_METHOD(TestSettingLine, "Outer blanks are cut", "[SettingLine][testTrimmed]")
{
    REQUIRE(string_views::SettingLine::getTrimmed("  living room ") == "living room");
    REQUIRE(string_views::SettingLine::getTrimmed("   ").empty());
    REQUIRE(string_views::SettingLine::getTrimmed("").empty());
}

TEST_CASE_METHOD(TestSettingLine, "A line has name and value", "[SettingLine][testParts]")
{
    REQUIRE(string_views::SettingLine::getName(line) == "room");
    REQUIRE(string_views::SettingLine::getValue(line) == "living room");
}

TEST_CASE_METHOD(TestSettingLine, "A line needs no blanks", "[SettingLine][testParts]")
{
    REQUIRE(string_views::SettingLine::getName("room=cellar") == "room");
    REQUIRE(string_views::SettingLine::getValue("room=cellar") == "cellar");
}

TEST_CASE_METHOD(TestSettingLine, "A line may have no value", "[SettingLine][testParts]")
{
    REQUIRE(string_views::SettingLine::getName("room") == "room");
    REQUIRE(string_views::SettingLine::getValue("room").empty());
}
