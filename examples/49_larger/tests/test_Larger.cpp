#include <string>

#include <catch2/catch_all.hpp>

#include "../include/Larger.h"

TEST_CASE("The larger int is returned", "[Larger][testInt]")
{
    REQUIRE(larger::getLarger(3, 7) == 7);
    REQUIRE(larger::getLarger(7, 3) == 7);
}

TEST_CASE("The larger double is returned", "[Larger][testDouble]")
{
    REQUIRE(larger::getLarger(2.5, 4.5) == Catch::Approx(4.5));
    REQUIRE(larger::getLarger(4.5, 2.5) == Catch::Approx(4.5));
}

TEST_CASE("The later std::string is returned", "[Larger][testString]")
{
    const std::string first = "apple";
    const std::string second = "pear";
    REQUIRE(larger::getLarger(first, second) == second);
    REQUIRE(larger::getLarger(second, first) == second);
}
