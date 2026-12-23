#include "../include/Bank.h"

namespace bank::Bank {

Bank::Bank()
    : nextNumber(1)
{}

int Bank::openAccount(const std::string &owner)
{
    // each number is used once
    const int number = this->nextNumber;
    ++this->nextNumber;

    // the list keeps the new account
    this->accounts.push_back(Account::Account(number, owner));

    // expose the number of the account
    return number;
}

Account::ResultType Bank::deposit(const int number, const int64_t cents)
{
    // with & it is the account in the list, not a copy
    for (Account::Account &account : this->accounts) {
        if (account.getNumber() == number) {
            if (!account.deposit(cents)) {
                return Account::ResultType::WRONG_AMOUNT;
            }
            return Account::ResultType::DONE;
        }
    }

    // no account has this number
    return Account::ResultType::UNKNOWN_ACCOUNT;
}

Account::ResultType Bank::withdraw(const int number, const int64_t cents)
{
    // with & it is the account in the list again
    for (Account::Account &account : this->accounts) {
        if (account.getNumber() == number) {
            return account.withdraw(cents);
        }
    }

    // no account has this number
    return Account::ResultType::UNKNOWN_ACCOUNT;
}

std::optional<Account::Account> Bank::getAccountWithNumber(const int number) const
{
    // only read, the caller gets a copy
    for (const Account::Account &account : this->accounts) {
        if (account.getNumber() == number) {
            return account;
        }
    }

    // no account has this number
    return std::nullopt;
}

} // namespace bank::Bank
