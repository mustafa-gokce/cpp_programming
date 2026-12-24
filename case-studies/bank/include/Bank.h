#ifndef BANK_BANK_H
#define BANK_BANK_H

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "../include/Account.h"

namespace bank::Bank {

// all accounts of the bank
class Bank
{
public:
    /*
     * Create a bank without accounts.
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
    [[nodiscard]] Account::ResultType deposit(const int number, const int64_t cents);

    /*
     * Take money from the account with this number.
     */
    [[nodiscard]] Account::ResultType withdraw(const int number, const int64_t cents);

    /*
     * Move money from the sender to the receiver.
     * A refused transfer changes nothing.
     */
    [[nodiscard]] Account::ResultType transfer(const int sender,
                                               const int receiver,
                                               const int64_t cents);

    /*
     * Get a copy of the account with this number.
     * Return nothing when there is no such account.
     */
    [[nodiscard]] std::optional<Account::Account> getAccountWithNumber(const int number) const;

    /*
     * Get copies of all accounts, the highest balance first.
     * For equal balances the smaller number comes first.
     */
    [[nodiscard]] std::vector<Account::Account> getRanking() const;

private:
    /*
     * Find the account with this number.
     * Return end() when there is no such account.
     */
    [[nodiscard]] std::vector<Account::Account>::iterator getPositionWithNumber(const int number);

private:
    std::vector<Account::Account> accounts; // in order of opening
    int nextNumber;                         // for the next account
};

} // namespace bank::Bank

#endif // BANK_BANK_H
