#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <cstdint>
#include <string>

namespace bank::Account {

/*
 * The result of a change of money.
 */
enum class ResultType : uint8_t {
    UNKNOWN = 0,          // not set
    DONE = 1,             // money moved
    WRONG_AMOUNT = 2,     // not allowed
    NOT_ENOUGH_MONEY = 3, // too little
    UNKNOWN_ACCOUNT = 4,  // no such number
};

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
     * Take out an amount in whole cents.
     * More than the balance is refused.
     */
    [[nodiscard]] ResultType withdraw(int64_t cents);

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
