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

class TestTransfer
{
public:
    /*
     * Transfer test fixture.
     * Ada has 1000 cents, and Bob has none.
     */
    TestTransfer()
        : bank()
        , ada(this->bank.openAccount("Ada"))
        , bob(this->bank.openAccount("Bob"))
    {
        REQUIRE(this->bank.deposit(this->ada, 1000) == bank::Account::ResultType::DONE);
    }

public:
    /*
     * Get the balance of one account.
     */
    [[nodiscard]] int64_t getBalanceWithNumber(const int number) const
    {
        // expose the balance of one account
        return this->bank.getAccountWithNumber(number).value().getBalance();
    }

    /*
     * Get the sum of both balances.
     */
    [[nodiscard]] int64_t getSum() const
    {
        // expose the money of both accounts
        return this->getBalanceWithNumber(this->ada) + this->getBalanceWithNumber(this->bob);
    }

public:
    bank::Bank::Bank bank; // bank with two accounts
    const int ada;         // number of the account of Ada
    const int bob;         // number of the account of Bob
};

TEST_CASE_METHOD(TestTransfer, "A transfer moves the money", "[Bank][testTransfer]")
{
    REQUIRE(bank.transfer(ada, bob, 400) == bank::Account::ResultType::DONE);
    REQUIRE(getBalanceWithNumber(ada) == 600);
    REQUIRE(getBalanceWithNumber(bob) == 400);
}

TEST_CASE_METHOD(TestTransfer, "The sum stays the same", "[Bank][testTransfer]")
{
    // 1400 cents are more than Ada has
    REQUIRE(bank.transfer(ada, bob, 1400) == bank::Account::ResultType::NOT_ENOUGH_MONEY);
    REQUIRE(getSum() == 1000);
}

TEST_CASE_METHOD(TestTransfer, "A wrong transfer changes nothing", "[Bank][testTransfer]")
{
    static constexpr int unknownNumber = 9;
    REQUIRE(bank.transfer(ada, unknownNumber, 400) == bank::Account::ResultType::UNKNOWN_ACCOUNT);
    REQUIRE(getSum() == 1000);
    REQUIRE(bank.transfer(unknownNumber, ada, 400) == bank::Account::ResultType::UNKNOWN_ACCOUNT);
    REQUIRE(getSum() == 1000);
    REQUIRE(bank.transfer(ada, bob, -400) == bank::Account::ResultType::WRONG_AMOUNT);
    REQUIRE(getSum() == 1000);
}

TEST_CASE_METHOD(TestTransfer, "The highest balance comes first", "[Bank][testRanking]")
{
    REQUIRE(bank.deposit(bob, 2000) == bank::Account::ResultType::DONE);
    const std::vector<bank::Account::Account> ranking = bank.getRanking();
    REQUIRE(ranking.size() == static_cast<std::size_t>(2));
    REQUIRE(ranking.at(0).getOwner() == "Bob");
    REQUIRE(ranking.at(1).getOwner() == "Ada");
}

TEST_CASE_METHOD(TestTransfer, "For equal balances the number decides", "[Bank][testRanking]")
{
    REQUIRE(bank.deposit(bob, 1000) == bank::Account::ResultType::DONE);
    const std::vector<bank::Account::Account> ranking = bank.getRanking();
    REQUIRE(ranking.at(0).getNumber() == ada);
    REQUIRE(ranking.at(1).getNumber() == bob);
}
