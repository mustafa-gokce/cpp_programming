#include <stdexcept>

#include <catch2/catch_all.hpp>

#include "../include/Percent.h"

/*
 * Get whether the constructor refuses a value.
 */
static bool isRefused(const int value)
{
    // try to create the object, and catch what the constructor throws
    try {
        const percent::Percent::Percent percentage(value);
    } catch (const std::invalid_argument &) {
        return true;
    }

    // nothing was thrown
    return false;
}

TEST_CASE("The limits 0 and 100 are accepted", "[Percent][testLimits]")
{
    const percent::Percent::Percent smallest(0);
    const percent::Percent::Percent largest(100);
    REQUIRE(smallest.getValue() == 0);
    REQUIRE(largest.getValue() == 100);
}

TEST_CASE("A value outside 0 to 100 throws", "[Percent][testRefused]")
{
    REQUIRE(isRefused(-1));
    REQUIRE(isRefused(101));
}
