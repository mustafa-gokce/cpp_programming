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

// two accounts, only Ada has money
class TestTransfer
{
public:
    /*
     * Open both accounts and give Ada 1000 cents.
     */
    TestTransfer()
        : bank()
        , ada(bank.openAccount("Ada"))
        , bob(bank.openAccount("Bob"))
    {
        REQUIRE(bank.deposit(ada, 1000) == bank::Account::ResultType::DONE);
    }

public:
    /*
     * Get the balance of one account.
     */
    [[nodiscard]] int64_t getBalance(const int number) const
    {
        return this->bank.getAccountWithNumber(number).value().getBalance();
    }

    /*
     * Get the sum of both balances.
     */
    [[nodiscard]] int64_t getSum() const
    {
        return this->getBalance(this->ada) + this->getBalance(this->bob);
    }

public:
    bank::Bank::Bank bank; // new for each test
    int ada;               // number of her account
    int bob;               // number of his account
};

TEST_CASE_METHOD(TestTransfer, "A transfer moves the money", "[Bank][testTransfer]")
{
    REQUIRE(bank.transfer(ada, bob, 400) == bank::Account::ResultType::DONE);
    REQUIRE(getBalance(ada) == 600);
    REQUIRE(getBalance(bob) == 400);
}

TEST_CASE_METHOD(TestTransfer, "The sum stays the same", "[Bank][testTransfer]")
{
    REQUIRE(bank.transfer(ada, bob, 1400) == bank::Account::ResultType::NOT_ENOUGH_MONEY);
    REQUIRE(getSum() == 1000);
}

TEST_CASE_METHOD(TestTransfer, "A wrong transfer changes nothing", "[Bank][testTransfer]")
{
    REQUIRE(bank.transfer(ada, 9, 400) == bank::Account::ResultType::UNKNOWN_ACCOUNT);
    REQUIRE(getSum() == 1000);
    REQUIRE(bank.transfer(ada, bob, -400) == bank::Account::ResultType::WRONG_AMOUNT);
    REQUIRE(getSum() == 1000);
}

TEST_CASE_METHOD(TestTransfer, "The highest balance comes first", "[Bank][testRanking]")
{
    REQUIRE(bank.deposit(bob, 2000) == bank::Account::ResultType::DONE);
    const std::vector<bank::Account::Account> ranking = bank.getRanking();
    REQUIRE(ranking.size() == static_cast<std::size_t>(2));
    REQUIRE(ranking[0].getOwner() == "Bob");
    REQUIRE(ranking[1].getOwner() == "Ada");
}

TEST_CASE_METHOD(TestTransfer, "For equal balances the number decides", "[Bank][testRanking]")
{
    REQUIRE(bank.deposit(bob, 1000) == bank::Account::ResultType::DONE);
    const std::vector<bank::Account::Account> ranking = bank.getRanking();
    REQUIRE(ranking[0].getNumber() == ada);
    REQUIRE(ranking[1].getNumber() == bob);
}
