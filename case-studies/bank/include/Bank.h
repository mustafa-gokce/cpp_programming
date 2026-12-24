#ifndef BANK_BANK_H
#define BANK_BANK_H

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "../include/Account.h"

namespace bank::Bank {

class Bank
{
public:
    /*
     * All accounts of one bank.
     * A new bank has no account.
     */
    Bank();

public:
    /*
     * Open an account for an owner.
     * Return the number of the account.
     */
    [[nodiscard]] int openAccount(const std::string &owner);

    /*
     * Add money to the account with this number.
     */
    [[nodiscard]] Account::ResultType deposit(int number, int64_t cents);

    /*
     * Take money from the account with this number.
     */
    [[nodiscard]] Account::ResultType withdraw(int number, int64_t cents);

    /*
     * Move money from the sender to the receiver.
     * Both accounts must exist, and the sender needs enough money.
     * The amount must be larger than zero.
     * A refused transfer changes nothing.
     */
    [[nodiscard]] Account::ResultType transfer(int sender, int receiver, int64_t cents);

    /*
     * Get a copy of the account with this number.
     * Return nothing when there is no such account.
     */
    [[nodiscard]] std::optional<Account::Account> getAccountWithNumber(int number) const;

    /*
     * Get copies of all accounts, the highest balance first.
     * For equal balances the smaller number comes first.
     */
    [[nodiscard]] std::vector<Account::Account> getRanking() const;

private:
    /*
     * Get the position of the account with this number.
     * It is end() when there is no such account.
     */
    [[nodiscard]] std::vector<Account::Account>::iterator getPositionWithNumber(int number);

private:
    std::vector<Account::Account> accounts; // all accounts in the order of their opening
    int nextNumber;                         // number of the next account
};

} // namespace bank::Bank

#endif // BANK_BANK_H
