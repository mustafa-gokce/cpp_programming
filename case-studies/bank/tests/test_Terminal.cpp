#include <catch2/catch_all.hpp>

#include "../include/Terminal.h"

// what every test of the terminal needs
class TestTerminal
{
public:
    bank::Terminal::Terminal terminal; // new for each test
};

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

TEST_CASE_METHOD(TestTerminal, "An amount above the limit is refused", "[Terminal][testLimit]")
{
    REQUIRE(terminal.execute("deposit 1 100000001") == "The limit is 1000000.00");
}
