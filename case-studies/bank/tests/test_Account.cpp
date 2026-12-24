#include <catch2/catch_all.hpp>

#include "../include/Account.h"

class TestAccount
{
public:
    /*
     * Account test fixture.
     * It has account 1 of Ada.
     */
    TestAccount()
        : account(1, "Ada")
    {}

public:
    bank::Account::Account account; // account 1 of Ada, empty
};

TEST_CASE_METHOD(TestAccount, "A new account is empty", "[Account][testNew]")
{
    REQUIRE(account.getNumber() == 1);
    REQUIRE(account.getOwner() == "Ada");
    REQUIRE(account.getBalance() == 0);
}

TEST_CASE_METHOD(TestAccount, "A deposit raises the balance", "[Account][testDeposit]")
{
    REQUIRE(account.deposit(500));
    REQUIRE(account.getBalance() == 500);
}

TEST_CASE_METHOD(TestAccount, "Zero and less are refused", "[Account][testDeposit]")
{
    REQUIRE_FALSE(account.deposit(0));
    REQUIRE_FALSE(account.deposit(-500));
    REQUIRE(account.getBalance() == 0);
}

TEST_CASE_METHOD(TestAccount, "A withdrawal lowers the balance", "[Account][testWithdraw]")
{
    REQUIRE(account.deposit(500));
    REQUIRE(account.withdraw(200) == bank::Account::ResultType::DONE);
    REQUIRE(account.getBalance() == 300);
}

TEST_CASE_METHOD(TestAccount, "At most the balance is paid out", "[Account][testWithdraw]")
{
    REQUIRE(account.deposit(500));
    REQUIRE(account.withdraw(501) == bank::Account::ResultType::NOT_ENOUGH_MONEY);
    REQUIRE(account.getBalance() == 500);
    REQUIRE(account.withdraw(500) == bank::Account::ResultType::DONE);
    REQUIRE(account.getBalance() == 0);
}

TEST_CASE_METHOD(TestAccount, "Zero and less are not paid out", "[Account][testWithdraw]")
{
    REQUIRE(account.withdraw(-5000) == bank::Account::ResultType::WRONG_AMOUNT);
    REQUIRE(account.withdraw(0) == bank::Account::ResultType::WRONG_AMOUNT);
    REQUIRE(account.getBalance() == 0);
}

TEST_CASE_METHOD(TestAccount, "The changes add up to the balance", "[Account][testHistory]")
{
    // a deposit and a withdrawal are two changes
    REQUIRE(account.deposit(500));
    REQUIRE(account.withdraw(200) == bank::Account::ResultType::DONE);

    // add all changes, also the negative ones
    int64_t sum = 0;
    for (const int64_t change : account.getHistory()) {
        sum += change;
    }
    REQUIRE(sum == account.getBalance());
}
