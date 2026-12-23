#include <catch2/catch_all.hpp>

#include <cstddef>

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
