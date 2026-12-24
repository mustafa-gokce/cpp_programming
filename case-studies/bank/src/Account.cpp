#include "../include/Account.h"

namespace bank::Account {

Account::Account(const int number, const std::string &owner)
    : number(number)
    , owner(owner)
    , balance(0)
{}

bool Account::deposit(const int64_t cents)
{
    // only more than zero is a deposit
    if (cents <= 0) {
        return false;
    }

    this->changeBalance(cents);
    return true;
}

ResultType Account::withdraw(const int64_t cents)
{
    // a negative amount would add money
    if (cents <= 0) {
        return ResultType::WRONG_AMOUNT;
    }

    // never more than the balance
    if (cents > this->balance) {
        return ResultType::NOT_ENOUGH_MONEY;
    }

    this->changeBalance(-cents);
    return ResultType::DONE;
}

int Account::getNumber() const
{
    return this->number;
}

std::string Account::getOwner() const
{
    return this->owner;
}

int64_t Account::getBalance() const
{
    return this->balance;
}

const std::vector<int64_t> &Account::getHistory() const
{
    return this->history;
}

void Account::changeBalance(const int64_t cents)
{
    // the only place that changes money
    this->balance += cents;
    this->history.push_back(cents);
}

} // namespace bank::Account
