#include "../include/Bank.h"

#include <algorithm>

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
    // end() means that there is no such account
    const std::vector<Account::Account>::iterator found = this->getPositionWithNumber(number);
    if (found == this->accounts.end()) {
        return Account::ResultType::UNKNOWN_ACCOUNT;
    }

    // found leads to the account in the list, not to a copy
    if (!found->deposit(cents)) {
        return Account::ResultType::WRONG_AMOUNT;
    }
    return Account::ResultType::DONE;
}

Account::ResultType Bank::withdraw(const int number, const int64_t cents)
{
    // the account itself again
    const std::vector<Account::Account>::iterator found = this->getPositionWithNumber(number);
    if (found == this->accounts.end()) {
        return Account::ResultType::UNKNOWN_ACCOUNT;
    }
    return found->withdraw(cents);
}

Account::ResultType Bank::transfer(const int sender, const int receiver, const int64_t cents)
{
    // check first what the deposit could refuse
    if (cents <= 0) {
        return Account::ResultType::WRONG_AMOUNT;
    }
    if (!this->getAccountWithNumber(receiver).has_value()) {
        return Account::ResultType::UNKNOWN_ACCOUNT;
    }

    // a refused withdrawal has changed nothing
    const Account::ResultType result = this->withdraw(sender, cents);
    if (result != Account::ResultType::DONE) {
        return result;
    }

    // after the checks the deposit is accepted
    return this->deposit(receiver, cents);
}

std::optional<Account::Account> Bank::getAccountWithNumber(const int number) const
{
    // in a const function the position only reads
    const auto hasNumber = [number](const Account::Account &account) {
        return account.getNumber() == number;
    };
    const std::vector<Account::Account>::const_iterator found = std::find_if(this->accounts.begin(),
                                                                             this->accounts.end(),
                                                                             hasNumber);

    // the caller gets a copy of the account
    if (found == this->accounts.end()) {
        return std::nullopt;
    }
    return *found;
}

std::vector<Account::Account> Bank::getRanking() const
{
    // sort a copy, the bank keeps its own order
    std::vector<Account::Account> ranking = this->accounts;

    // true means that first comes before second
    const auto isBefore = [](const Account::Account &first, const Account::Account &second) {
        if (first.getBalance() == second.getBalance()) {
            return first.getNumber() < second.getNumber();
        }
        return first.getBalance() > second.getBalance();
    };

    std::sort(ranking.begin(), ranking.end(), isBefore);
    return ranking;
}

std::vector<Account::Account>::iterator Bank::getPositionWithNumber(const int number)
{
    // find_if stops at the first account with this number
    const auto hasNumber = [number](const Account::Account &account) {
        return account.getNumber() == number;
    };
    return std::find_if(this->accounts.begin(), this->accounts.end(), hasNumber);
}

} // namespace bank::Bank
