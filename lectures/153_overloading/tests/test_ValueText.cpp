#include <string>

#include <catch2/catch_all.hpp>

#include "../include/ValueText.h"

class TestValueText
{
public:
    /*
     * Value text test fixture.
     * It has a room name and a temperature.
     */
    TestValueText()
        : room("kitchen")
        , temperature(21.456)
    {}

    // delete copy and move operators
    TestValueText(const TestValueText &) = delete;
    TestValueText &operator=(const TestValueText &) = delete;
    TestValueText(TestValueText &&) = delete;
    TestValueText &operator=(TestValueText &&) = delete;

protected:
    const std::string room;   // text without quotation marks
    const double temperature; // number with three digits behind the point
};

TEST_CASE_METHOD(TestValueText, "Each type has its own text", "[ValueText][testOverload]")
{
    REQUIRE(overloading::ValueText::getText(true) == "yes");
    REQUIRE(overloading::ValueText::getText(false) == "no");
    REQUIRE(overloading::ValueText::getText(4) == "4");
    REQUIRE(overloading::ValueText::getText(room) == "'kitchen'");
}

TEST_CASE_METHOD(TestValueText, "Two digits are the default", "[ValueText][testDigits]")
{
    REQUIRE(overloading::ValueText::getText(temperature) == "21.46");
    REQUIRE(overloading::ValueText::getText(temperature, 1) == "21.5");
    REQUIRE(overloading::ValueText::getText(temperature, 0) == "21");
}
