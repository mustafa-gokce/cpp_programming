#include <catch2/catch_all.hpp>

#include "../include/Command.h"

using namespace text_game;

TEST_CASE("A command type has its word", "[Command][testType]")
{
    REQUIRE(Command::fromCommandType(Command::CommandType::UNKNOWN) == "unknown");
    REQUIRE(Command::fromCommandType(Command::CommandType::LOOK) == "look");
    REQUIRE(Command::fromCommandType(Command::CommandType::GO) == "go");
    REQUIRE(Command::fromCommandType(Command::CommandType::TAKE) == "take");
    REQUIRE(Command::fromCommandType(Command::CommandType::DROP) == "drop");
    REQUIRE(Command::fromCommandType(Command::CommandType::INVENTORY) == "inventory");
    REQUIRE(Command::fromCommandType(Command::CommandType::TALK) == "talk");
    REQUIRE(Command::fromCommandType(Command::CommandType::HELP) == "help");
    REQUIRE(Command::fromCommandType(Command::CommandType::QUIT) == "quit");
}

TEST_CASE("A word gives its command type", "[Command][testType]")
{
    REQUIRE(Command::toCommandType("look") == Command::CommandType::LOOK);
    REQUIRE(Command::toCommandType("go") == Command::CommandType::GO);
    REQUIRE(Command::toCommandType("take") == Command::CommandType::TAKE);
    REQUIRE(Command::toCommandType("drop") == Command::CommandType::DROP);
    REQUIRE(Command::toCommandType("inventory") == Command::CommandType::INVENTORY);
    REQUIRE(Command::toCommandType("talk") == Command::CommandType::TALK);
    REQUIRE(Command::toCommandType("help") == Command::CommandType::HELP);
    REQUIRE(Command::toCommandType("quit") == Command::CommandType::QUIT);
}

TEST_CASE("Any other text gives UNKNOWN", "[Command][testType]")
{
    REQUIRE(Command::toCommandType("dance") == Command::CommandType::UNKNOWN);
    REQUIRE(Command::toCommandType("LOOK") == Command::CommandType::UNKNOWN);
    REQUIRE(Command::toCommandType(" look") == Command::CommandType::UNKNOWN);
    REQUIRE(Command::toCommandType("") == Command::CommandType::UNKNOWN);
}

TEST_CASE("A line gives a command and a word", "[Command][testParse]")
{
    const Command::Command command = Command::parseCommand("go north");
    REQUIRE(command.type == Command::CommandType::GO);
    REQUIRE(command.word == "north");
}

TEST_CASE("A command can stand alone", "[Command][testParse]")
{
    const Command::Command command = Command::parseCommand("look");
    REQUIRE(command.type == Command::CommandType::LOOK);
    REQUIRE(command.word.empty());
}

TEST_CASE("An unknown word gives UNKNOWN", "[Command][testUnknown]")
{
    const Command::Command command = Command::parseCommand("dance north");
    REQUIRE(command.type == Command::CommandType::UNKNOWN);
    REQUIRE(command.word.empty());
}

TEST_CASE("An empty line gives UNKNOWN", "[Command][testUnknown]")
{
    const Command::Command command = Command::parseCommand("");
    REQUIRE(command.type == Command::CommandType::UNKNOWN);
}

TEST_CASE("A third word gives UNKNOWN", "[Command][testUnknown]")
{
    const Command::Command command = Command::parseCommand("go north now");
    REQUIRE(command.type == Command::CommandType::UNKNOWN);
}
