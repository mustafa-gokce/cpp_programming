#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <cstdint>
#include <string>

namespace bank::Account {

class Account
{
public:
    /*
     * One account of the bank.
     * A new account is empty.
     */
    explicit Account(int number, const std::string &owner);

public:
    /*
     * Add an amount in whole cents.
     * It must be larger than zero.
     * Return false when it is refused.
     */
    [[nodiscard]] bool deposit(int64_t cents);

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
    int number;        // number of the account
    std::string owner; // name of the owner
    int64_t balance;   // balance in cents
};

} // namespace bank::Account

#endif // BANK_ACCOUNT_H
