#include <catch2/catch_all.hpp>

#include "../include/Money.h"

TEST_CASE("0 cents are written as 0.00", "[Money][testText]")
{
    REQUIRE(bank::Money::getMoneyText(0) == "0.00");
}

TEST_CASE("5 cents are written as 0.05", "[Money][testText]")
{
    REQUIRE(bank::Money::getMoneyText(5) == "0.05");
}

TEST_CASE("10 cents are written as 0.10", "[Money][testText]")
{
    REQUIRE(bank::Money::getMoneyText(10) == "0.10");
}

TEST_CASE("1250 cents are written as 12.50", "[Money][testText]")
{
    REQUIRE(bank::Money::getMoneyText(1250) == "12.50");
}

TEST_CASE("A negative amount has one sign in front", "[Money][testText]")
{
    REQUIRE(bank::Money::getMoneyText(-5) == "-0.05");
    REQUIRE(bank::Money::getMoneyText(-1250) == "-12.50");
}
