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

    this->accounts.push_back(Account::Account(number, owner));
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
    return Account::ResultType::UNKNOWN_ACCOUNT;
}

Account::ResultType Bank::withdraw(const int number, const int64_t cents)
{
    // the account itself again
    for (Account::Account &account : this->accounts) {
        if (account.getNumber() == number) {
            return account.withdraw(cents);
        }
    }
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
    return std::nullopt;
}

} // namespace bank::Bank
