#include <catch2/catch_all.hpp>

#include "../include/Terminal.h"

/*
 * Terminal test fixture.
 * Its bank has no account.
 */
class TestTerminal
{
public:
    bank::Terminal::Terminal terminal; // terminal of an empty bank
};

TEST_CASE_METHOD(TestTerminal, "A command type has its word", "[Terminal][testType]")
{
    REQUIRE(bank::Terminal::fromCommandType(bank::Terminal::CommandType::UNKNOWN) == "unknown");
    REQUIRE(bank::Terminal::fromCommandType(bank::Terminal::CommandType::OPEN) == "open");
    REQUIRE(bank::Terminal::fromCommandType(bank::Terminal::CommandType::DEPOSIT) == "deposit");
    REQUIRE(bank::Terminal::fromCommandType(bank::Terminal::CommandType::WITHDRAW) == "withdraw");
}

TEST_CASE_METHOD(TestTerminal, "A word gives its command type", "[Terminal][testType]")
{
    REQUIRE(bank::Terminal::toCommandType("open") == bank::Terminal::CommandType::OPEN);
    REQUIRE(bank::Terminal::toCommandType("deposit") == bank::Terminal::CommandType::DEPOSIT);
    REQUIRE(bank::Terminal::toCommandType("withdraw") == bank::Terminal::CommandType::WITHDRAW);
}

TEST_CASE_METHOD(TestTerminal, "Any other text gives UNKNOWN", "[Terminal][testType]")
{
    REQUIRE(bank::Terminal::toCommandType("close") == bank::Terminal::CommandType::UNKNOWN);
    REQUIRE(bank::Terminal::toCommandType("OPEN") == bank::Terminal::CommandType::UNKNOWN);
    REQUIRE(bank::Terminal::toCommandType(" open") == bank::Terminal::CommandType::UNKNOWN);
    REQUIRE(bank::Terminal::toCommandType("") == bank::Terminal::CommandType::UNKNOWN);
}

TEST_CASE_METHOD(TestTerminal, "A command is answered with a sentence", "[Terminal][testExecute]")
{
    REQUIRE(terminal.execute("open Ada") == "Account 1 belongs to Ada");
    REQUIRE(terminal.execute("deposit 1 5000") == "Done");
    REQUIRE(terminal.execute("withdraw 1 9000") == "Not enough money");
}

TEST_CASE_METHOD(TestTerminal, "A wrong command gets a usage line", "[Terminal][testUsage]")
{
    REQUIRE(terminal.execute("close 1") == "Commands: open, deposit, withdraw");
    REQUIRE(terminal.execute("open") == "Usage: open NAME");
    REQUIRE(terminal.execute("deposit 1") == "Usage: deposit NUMBER CENTS");
    REQUIRE(terminal.execute("withdraw 1 5.50") == "Usage: withdraw NUMBER CENTS");
}

TEST_CASE_METHOD(TestTerminal, "An amount of zero or less is refused", "[Terminal][testAmount]")
{
    REQUIRE(terminal.execute("open Ada") == "Account 1 belongs to Ada");
    REQUIRE(terminal.execute("deposit 1 0") == "The amount must be above 0.00");
    REQUIRE(terminal.execute("deposit 1 -5") == "The amount must be above 0.00");
}

TEST_CASE_METHOD(TestTerminal, "An amount above the limit is refused", "[Terminal][testLimit]")
{
    REQUIRE(terminal.execute("open Ada") == "Account 1 belongs to Ada");
    REQUIRE(terminal.execute("deposit 1 100000001") == "The limit is 1000000.00");
    REQUIRE(terminal.execute("deposit 1 100000000") == "Done");
}
