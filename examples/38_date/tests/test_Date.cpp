#include <sstream>

#include <catch2/catch_all.hpp>

#include "../include/Date.h"

// the dates that the tests compare
class TestDate
{
public:
    /*
     * Create a date, a copy and three others.
     */
    TestDate()
        : first{2027, 1, 5}
        , same{2027, 1, 5}
        , otherYear{2028, 1, 5}
        , otherMonth{2027, 2, 5}
        , otherDay{2027, 1, 6}
    {}

public:
    date::Date::Date first;      // 5 January 2027
    date::Date::Date same;       // the same values
    date::Date::Date otherYear;  // one year later
    date::Date::Date otherMonth; // one month later
    date::Date::Date otherDay;   // one day later
};

TEST_CASE_METHOD(TestDate, "Same values are equal", "[Date][testEqual]")
{
    REQUIRE(first == same);
}

TEST_CASE_METHOD(TestDate, "One other value is not equal", "[Date][testEqual]")
{
    REQUIRE_FALSE(first == otherYear);
    REQUIRE_FALSE(first == otherMonth);
    REQUIRE_FALSE(first == otherDay);
}

TEST_CASE_METHOD(TestDate, "Month and day are printed with two digits", "[Date][testPrint]")
{
    std::ostringstream output;
    output << first;
    REQUIRE(output.str() == "2027-01-05");
}

TEST_CASE_METHOD(TestDate, "Printing keeps the fill character", "[Date][testPrint]")
{
    std::ostringstream output;
    output << first;
    REQUIRE(output.fill() == ' ');
}
