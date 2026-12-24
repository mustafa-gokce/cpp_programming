#include "../include/Account.h"

namespace bank::Account {

Account::Account(const int number, const std::string &owner)
    : number(number)
    , owner(owner)
    , balance(0)
{}

bool Account::deposit(const int64_t cents)
{
    // amount must be larger than zero
    if (cents <= 0) {
        return false;
    }

    // the amount is checked, so it goes to the balance
    this->changeBalance(cents);

    // the money is in the account
    return true;
}

ResultType Account::withdraw(const int64_t cents)
{
    // amount must be larger than zero, a negative one would add money
    if (cents <= 0) {
        return ResultType::WRONG_AMOUNT;
    }

    // amount must not be above the balance
    if (cents > this->balance) {
        return ResultType::NOT_ENOUGH_MONEY;
    }

    // the account has enough money for it
    this->changeBalance(-cents);

    // the money has left the account
    return ResultType::DONE;
}

int Account::getNumber() const
{
    // expose the number
    return this->number;
}

std::string Account::getOwner() const
{
    // expose the owner
    return this->owner;
}

int64_t Account::getBalance() const
{
    // expose the balance
    return this->balance;
}

const std::vector<int64_t> &Account::getHistory() const
{
    // expose the changes
    return this->history;
}

void Account::changeBalance(const int64_t cents)
{
    // the only place that changes money
    this->balance += cents;
    this->history.push_back(cents);
}

} // namespace bank::Account
