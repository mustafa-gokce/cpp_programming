#include <catch2/catch_all.hpp>

#include "../include/Bank.h"

// what every test of the bank needs
class TestBank
{
public:
    /*
     * Create a bank with one account of Ada.
     */
    TestBank()
        : bank()
        , number(bank.openAccount("Ada"))
    {}

public:
    bank::Bank::Bank bank; // new for each test
    int number;            // of the account of Ada
};

TEST_CASE_METHOD(TestBank, "Each account gets the next number", "[Bank][testOpen]")
{
    REQUIRE(number == 1);
    REQUIRE(bank.openAccount("Bob") == 2);
    REQUIRE(bank.getAccountWithNumber(2).value().getOwner() == "Bob");
}

TEST_CASE_METHOD(TestBank, "Money moves in the bank itself", "[Bank][testChange]")
{
    REQUIRE(bank.deposit(number, 500) == bank::Account::ResultType::DONE);
    REQUIRE(bank.withdraw(number, 200) == bank::Account::ResultType::DONE);
    REQUIRE(bank.getAccountWithNumber(number).value().getBalance() == 300);
}

TEST_CASE_METHOD(TestBank, "A deposit of zero is refused", "[Bank][testChange]")
{
    REQUIRE(bank.deposit(number, 0) == bank::Account::ResultType::WRONG_AMOUNT);
}

TEST_CASE_METHOD(TestBank, "An unknown number is reported", "[Bank][testUnknown]")
{
    REQUIRE(bank.deposit(9, 500) == bank::Account::ResultType::UNKNOWN_ACCOUNT);
    REQUIRE(bank.withdraw(9, 500) == bank::Account::ResultType::UNKNOWN_ACCOUNT);
    REQUIRE_FALSE(bank.getAccountWithNumber(9).has_value());
}

TEST_CASE_METHOD(TestBank, "A copy does not change the bank", "[Bank][testCopy]")
{
    std::optional<bank::Account::Account> copy = bank.getAccountWithNumber(number);
    REQUIRE(copy.value().deposit(500));
    REQUIRE(bank.getAccountWithNumber(number).value().getBalance() == 0);
}
