#include "../include/Bank.h"

#include <algorithm>

namespace bank::Bank {

/*
 * Get the position of the first account with this number.
 * It is cend() when there is no such account.
 */
static std::vector<Account::Account>::const_iterator getAccountPositionWithNumber(
    const std::vector<Account::Account> &accounts, const int number)
{
    // the wanted account has this number
    const auto isWanted = [number](const Account::Account &account) {
        return account.getNumber() == number;
    };

    // expose the position, find_if stops at the first match
    return std::find_if(accounts.cbegin(), accounts.cend(), isWanted);
}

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
    // account must exist, end() means that it does not
    const std::vector<Account::Account>::iterator iterator = this->getPositionWithNumber(number);
    if (iterator == this->accounts.end()) {
        return Account::ResultType::UNKNOWN_ACCOUNT;
    }

    // amount must be accepted, iterator leads to the account and not to a copy
    if (!iterator->deposit(cents)) {
        return Account::ResultType::WRONG_AMOUNT;
    }

    // expose what became of the deposit
    return Account::ResultType::DONE;
}

Account::ResultType Bank::withdraw(const int number, const int64_t cents)
{
    // account must exist
    const std::vector<Account::Account>::iterator iterator = this->getPositionWithNumber(number);
    if (iterator == this->accounts.end()) {
        return Account::ResultType::UNKNOWN_ACCOUNT;
    }

    // the account checks the amount itself
    return iterator->withdraw(cents);
}

Account::ResultType Bank::transfer(const int sender, const int receiver, const int64_t cents)
{
    // amount must be larger than zero
    if (cents <= 0) {
        return Account::ResultType::WRONG_AMOUNT;
    }

    // receiver must exist, so the deposit is never refused
    if (!this->getAccountWithNumber(receiver).has_value()) {
        return Account::ResultType::UNKNOWN_ACCOUNT;
    }

    // withdrawal must be done, a refused one has changed nothing
    const Account::ResultType result = this->withdraw(sender, cents);
    if (result != Account::ResultType::DONE) {
        return result;
    }

    // after the checks the deposit is accepted
    return this->deposit(receiver, cents);
}

std::optional<Account::Account> Bank::getAccountWithNumber(const int number) const
{
    // account must exist, cend() means that it does not
    const std::vector<Account::Account>::const_iterator iterator
        = getAccountPositionWithNumber(this->accounts, number);
    if (iterator == this->accounts.cend()) {
        return std::nullopt;
    }

    // expose a copy of the account
    return *iterator;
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

    // std::sort asks isBefore which of two comes first
    std::sort(ranking.begin(), ranking.end(), isBefore);

    // expose the ranking
    return ranking;
}

std::vector<Account::Account>::iterator Bank::getPositionWithNumber(const int number)
{
    // the search itself only reads
    const std::vector<Account::Account>::const_iterator iterator
        = getAccountPositionWithNumber(this->accounts, number);

    // expose the same position in a form that may change the account
    return this->accounts.begin() + (iterator - this->accounts.cbegin());
}

} // namespace bank::Bank
