#include <catch2/catch_all.hpp>

#include <cstddef>
#include <string>

#include "TextTools.h"

TEST_CASE("One space separates two words")
{
    REQUIRE(words::getWordCount("Ada Lovelace") == static_cast<std::size_t>(2));
}

TEST_CASE("Extra spaces add no words")
{
    REQUIRE(words::getWordCount("  Ada   Lovelace  ") == static_cast<std::size_t>(2));
}

TEST_CASE("An empty text has no words")
{
    REQUIRE(words::getWordCount("") == static_cast<std::size_t>(0));
}

TEST_CASE("A search for a word gives the index where it starts")
{
    const std::string address = "ada@example.com";
    REQUIRE(address.find("example") == static_cast<std::size_t>(4));
}

TEST_CASE("The user name is the part before the @")
{
    REQUIRE(words::getUserName("ada@example.com") == "ada");
}

TEST_CASE("A text without @ has no user name")
{
    REQUIRE(words::getUserName("ada.example.com").empty());
}
