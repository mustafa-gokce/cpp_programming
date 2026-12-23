#include <catch2/catch_all.hpp>

#include <vector>

#include "Average.h"

TEST_CASE("The average of 6 and 7 is 6.5")
{
    const std::vector<int> values{6, 7};
    REQUIRE(average::getAverage(values) == Catch::Approx(6.5));
}

TEST_CASE("The average of one value is this value")
{
    const std::vector<int> values{5};
    REQUIRE(average::getAverage(values) == Catch::Approx(5.0));
}

TEST_CASE("The average of an empty list is 0")
{
    const std::vector<int> values;
    REQUIRE(average::getAverage(values) == Catch::Approx(0.0));
}
