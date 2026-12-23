#include <catch2/catch_all.hpp>

#include "../include/Bank.h"

class TestBank
{
public:
    /*
     * Bank test fixture.
     * The bank has one account of Ada.
     */
    TestBank()
        : bank()
        , number(this->bank.openAccount("Ada"))
    {}

public:
    bank::Bank::Bank bank; // bank with one account
    const int number;      // number of the account of Ada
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
    static constexpr int unknownNumber = 9;
    REQUIRE(bank.deposit(unknownNumber, 500) == bank::Account::ResultType::UNKNOWN_ACCOUNT);
    REQUIRE(bank.withdraw(unknownNumber, 500) == bank::Account::ResultType::UNKNOWN_ACCOUNT);
    REQUIRE_FALSE(bank.getAccountWithNumber(unknownNumber).has_value());
}

TEST_CASE_METHOD(TestBank, "A copy does not change the bank", "[Bank][testCopy]")
{
    std::optional<bank::Account::Account> copy = bank.getAccountWithNumber(number);
    REQUIRE(copy.value().deposit(500));
    REQUIRE(bank.getAccountWithNumber(number).value().getBalance() == 0);
}
