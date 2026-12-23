#include <catch2/catch_all.hpp>

#include "../include/Square.h"

TEST_CASE("The square of 3 is 9")
{
    REQUIRE(square::getSquare(3) == 9);
}

TEST_CASE("The square of a negative number is positive")
{
    REQUIRE(square::getSquare(-4) == 16);
}
