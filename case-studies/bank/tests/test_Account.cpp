#include <catch2/catch_all.hpp>

#include "../include/Account.h"

// what every test of the account needs
class TestAccount
{
public:
    /*
     * Create account 1 of Ada.
     */
    TestAccount()
        : account(1, "Ada")
    {}

public:
    bank::Account::Account account; // new for each test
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
