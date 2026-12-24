#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../include/Fields.h"

class TestFields
{
public:
    /*
     * Fields test fixture.
     * It has the three fields of one line.
     */
    TestFields()
        : screws{"screws", "120", "50"}
    {}

public:
    const std::vector<std::string> screws; // fields of a whole line
};

TEST_CASE_METHOD(TestFields, "A line is split at each separator", "[Fields][testSplit]")
{
    REQUIRE(fields::Fields::getFields("screws;120;50", ';') == screws);
}

TEST_CASE_METHOD(TestFields, "An empty line has no fields", "[Fields][testEmpty]")
{
    REQUIRE(fields::Fields::getFields("", ';').empty());
}

TEST_CASE_METHOD(TestFields, "A missing part is an empty field", "[Fields][testMissing]")
{
    // nothing in the middle, then nothing at the end
    const std::vector<std::string> middle{"screws", "", "50"};
    const std::vector<std::string> end{"screws", "120", ""};

    // each missing part is there as an empty field
    REQUIRE(fields::Fields::getFields("screws;;50", ';') == middle);
    REQUIRE(fields::Fields::getFields("screws;120;", ';') == end);
}

TEST_CASE_METHOD(TestFields, "A separator too many adds a field", "[Fields][testTooMany]")
{
    // the caller sees four fields and can refuse the line
    const std::size_t count = fields::Fields::getFields("screws;120;50;", ';').size();

    // the empty part at the end counts too
    REQUIRE(count == static_cast<std::size_t>(4));
}

TEST_CASE_METHOD(TestFields, "A whole number is read", "[Fields][testNumber]")
{
    REQUIRE(fields::Fields::getNumber("120") == 120);
}

TEST_CASE_METHOD(TestFields, "Other texts give no number", "[Fields][testRefused]")
{
    // the table of cases, each one is refused
    const std::vector<std::string> texts{"abc", "12abc", "", "99999999999"};

    // no text gives a number
    std::for_each(texts.cbegin(), texts.cend(), [](const std::string &text) {
        // shows the text when the check fails
        CAPTURE(text);

        // the text is refused
        REQUIRE(fields::Fields::getNumber(text) == std::nullopt);
    });
}
