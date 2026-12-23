#include <catch2/catch_all.hpp>

#include "LeapYear.h"

TEST_CASE("A year that 4 divides and 100 does not is a leap year")
{
    REQUIRE(leap_year::isLeapYear(2024));
}

TEST_CASE("A year that 4 does not divide is no leap year")
{
    REQUIRE_FALSE(leap_year::isLeapYear(2023));
}

TEST_CASE("A year that 100 divides and 400 does not is no leap year")
{
    REQUIRE_FALSE(leap_year::isLeapYear(1900));
}

TEST_CASE("A year that 400 divides is a leap year")
{
    REQUIRE(leap_year::isLeapYear(2000));
}
