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

    this->balance += cents;
    return true;
}

ResultType Account::withdraw(const int64_t cents)
{
    // never more than the balance
    if (cents > this->balance) {
        return ResultType::NOT_ENOUGH_MONEY;
    }

    this->balance -= cents;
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

} // namespace bank::Account
