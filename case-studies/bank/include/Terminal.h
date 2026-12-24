#ifndef BANK_TERMINAL_H
#define BANK_TERMINAL_H

#include <cstdint>
#include <sstream>
#include <string>

#include "../include/Account.h"
#include "../include/Bank.h"

namespace bank::Terminal {

/*
 * What the user wants to do with the bank.
 */
enum class CommandType : uint8_t {
    UNKNOWN = 0,  // not understood
    OPEN = 1,     // open an account
    DEPOSIT = 2,  // add money to an account
    WITHDRAW = 3, // take money from an account
    TRANSFER = 4, // move money from one account to another
    SHOW = 5,     // show one account
    RANKING = 6,  // show all accounts, the richest first
};

/*
 * Command type to string.
 */
std::string fromCommandType(CommandType commandType);

/*
 * String to command type.
 */
CommandType toCommandType(const std::string &commandType);

/*
 * Terminal that turns lines of text into calls of the bank.
 */
class Terminal
{
public:
    /*
     * Run the command of one line.
     * Return the answer as a sentence.
     */
    [[nodiscard]] std::string execute(const std::string &line);

private:
    /*
     * Show one account.
     * The words give its number.
     */
    [[nodiscard]] std::string showAccount(std::istringstream &words) const;

    /*
     * Show all accounts, the richest first.
     * The command takes no more words.
     */
    [[nodiscard]] std::string showRanking(std::istringstream &words) const;

    /*
     * Run deposit, withdraw or transfer.
     * The words give numbers and cents.
     */
    [[nodiscard]] std::string changeMoney(CommandType commandType, std::istringstream &words);

    /*
     * Get the line that shows one account.
     */
    [[nodiscard]] static std::string getAccountText(const Account::Account &account);

    /*
     * Get the sentence for a result.
     */
    [[nodiscard]] static std::string getResultText(Account::ResultType resultType);

private:
    Bank::Bank bank; // bank with all accounts
};

} // namespace bank::Terminal

#endif // BANK_TERMINAL_H
