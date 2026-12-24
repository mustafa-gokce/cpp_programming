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
    REQUIRE(terminal.execute("close 1")
            == "Commands: open, deposit, withdraw, transfer, show, quit");
    REQUIRE(terminal.execute("open") == "Usage: open NAME");
    REQUIRE(terminal.execute("deposit 1") == "Usage: deposit NUMBER CENTS");
    REQUIRE(terminal.execute("withdraw 1 5.50") == "Usage: withdraw NUMBER CENTS");
    REQUIRE(terminal.execute("show Ada") == "Usage: show NUMBER");
    REQUIRE(terminal.execute("transfer 1 500") == "Usage: transfer SENDER RECEIVER CENTS");
}

TEST_CASE_METHOD(TestTerminal, "An amount above the limit is refused", "[Terminal][testLimit]")
{
    REQUIRE(terminal.execute("deposit 1 100000001") == "The limit is 1000000.00");
}

TEST_CASE_METHOD(TestTerminal, "A session with two accounts", "[Terminal][testSession]")
{
    REQUIRE(terminal.execute("open Ada") == "Account 1 belongs to Ada");
    REQUIRE(terminal.execute("open Bob") == "Account 2 belongs to Bob");
    REQUIRE(terminal.execute("deposit 1 5000") == "Done");
    REQUIRE(terminal.execute("transfer 1 2 1500") == "Done");
    REQUIRE(terminal.execute("show 1") == "Account 1 of Ada: 35.00");
    REQUIRE(terminal.execute("show 2") == "Account 2 of Bob: 15.00");
    REQUIRE(terminal.execute("show 3") == "Unknown account");
}
