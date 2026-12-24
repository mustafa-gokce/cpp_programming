#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <cstdint>
#include <string>
#include <vector>

namespace bank::Account {

/*
 * The result of a change of money.
 */
enum class ResultType : uint8_t {
    UNKNOWN = 0,      // not set
    DONE,             // money moved
    WRONG_AMOUNT,     // not allowed
    NOT_ENOUGH_MONEY, // too little
    UNKNOWN_ACCOUNT   // no such number
};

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
     * Take out an amount in whole cents.
     * It must be larger than zero.
     * More than the balance is refused.
     */
    [[nodiscard]] ResultType withdraw(const int64_t cents);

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

    /*
     * Get all changes, oldest first.
     * The list can only be read.
     */
    [[nodiscard]] const std::vector<int64_t> &getHistory() const;

private:
    /*
     * Change the balance and note it.
     */
    void changeBalance(const int64_t cents);

private:
    int number;        // of the account
    std::string owner; // name
    int64_t balance;   // in cents

    std::vector<int64_t> history; // changes
};

} // namespace bank::Account

#endif // BANK_ACCOUNT_H
