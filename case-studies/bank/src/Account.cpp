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
    this->balance += cents;

    // the money is in the account
    return true;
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

} // namespace bank::Account
