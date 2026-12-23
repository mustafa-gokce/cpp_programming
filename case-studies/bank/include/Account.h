#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <cstdint>
#include <string>

namespace bank::Account {

// one account of the bank
class Account
{
public:
    /*
     * Create an empty account.
     */
    explicit Account(const int number, const std::string &owner);

public:
    /*
     * Add an amount in whole cents.
     * It must be larger than zero.
     * Return false when it is refused.
     */
    [[nodiscard]] bool deposit(const int64_t cents);

    /*
     * Get the number of the account.
     */
    [[nodiscard]] int getNumber() const;

    /*
     * Get the name of the owner.
     */
    [[nodiscard]] std::string getOwner() const;

    /*
     * Get the balance in whole cents.
     */
    [[nodiscard]] int64_t getBalance() const;

private:
    int number;        // of the account
    std::string owner; // name
    int64_t balance;   // in cents
};

} // namespace bank::Account

#endif // BANK_ACCOUNT_H
