#include <catch2/catch_all.hpp>

#include "TicketPrice.h"

TEST_CASE("On a weekday a ticket costs 5 euros from the age of 6")
{
    REQUIRE(ticket::getPrice(5, 1) == 0);
    REQUIRE(ticket::getPrice(6, 1) == 5);
}

TEST_CASE("On a weekday a ticket costs 10 euros from the age of 18")
{
    REQUIRE(ticket::getPrice(17, 1) == 5);
    REQUIRE(ticket::getPrice(18, 1) == 10);
}

TEST_CASE("A paid ticket costs 2 euros more from day 6")
{
    REQUIRE(ticket::getPrice(18, 5) == 10);
    REQUIRE(ticket::getPrice(18, 6) == 12);
}

TEST_CASE("A free ticket stays free at the weekend")
{
    REQUIRE(ticket::getPrice(5, 6) == 0);
}
