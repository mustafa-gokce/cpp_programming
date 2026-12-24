#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../include/Command.h"

TEST_CASE("A word gives its command type", "[Command][testType]")
{
    REQUIRE(inventory::Command::toCommandType("low") == inventory::Command::CommandType::LOW);
    REQUIRE(inventory::Command::toCommandType("add") == inventory::Command::CommandType::ADD);
    REQUIRE(inventory::Command::toCommandType("take") == inventory::Command::CommandType::TAKE);
}

TEST_CASE("Any other text gives UNKNOWN", "[Command][testType]")
{
    REQUIRE(inventory::Command::toCommandType("buy") == inventory::Command::CommandType::UNKNOWN);
    REQUIRE(inventory::Command::toCommandType("LOW") == inventory::Command::CommandType::UNKNOWN);
    REQUIRE(inventory::Command::toCommandType(" low") == inventory::Command::CommandType::UNKNOWN);
    REQUIRE(inventory::Command::toCommandType("") == inventory::Command::CommandType::UNKNOWN);
}

TEST_CASE("A call has a file, a command and its words", "[Command][testCall]")
{
    REQUIRE(inventory::Command::isValidCall({"stock.txt", "low"}));
    REQUIRE(inventory::Command::isValidCall({"stock.txt", "add", "screws", "5"}));
    REQUIRE(inventory::Command::isValidCall({"stock.txt", "take", "screws", "5"}));
}

TEST_CASE("A call without its command is refused", "[Command][testCall]")
{
    REQUIRE_FALSE(inventory::Command::isValidCall(std::vector<std::string>()));
    REQUIRE_FALSE(inventory::Command::isValidCall({"stock.txt"}));
    REQUIRE_FALSE(inventory::Command::isValidCall({"stock.txt", "buy", "screws", "5"}));
}

TEST_CASE("A call with a wrong number of words is refused", "[Command][testCall]")
{
    REQUIRE_FALSE(inventory::Command::isValidCall({"stock.txt", "low", "screws"}));
    REQUIRE_FALSE(inventory::Command::isValidCall({"stock.txt", "add", "screws"}));
    REQUIRE_FALSE(inventory::Command::isValidCall({"stock.txt", "take", "screws", "5", "6"}));
}
