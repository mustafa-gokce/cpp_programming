#ifndef BANK_TERMINAL_H
#define BANK_TERMINAL_H

#include <sstream>
#include <string>

#include "../include/Account.h"
#include "../include/Bank.h"

namespace bank::Terminal {

// turns lines of text into calls of the bank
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
    [[nodiscard]] std::string showAccount(std::istringstream &words);

    /*
     * Show all accounts, the richest first.
     * The command takes no more words.
     */
    [[nodiscard]] std::string showRanking(std::istringstream &words) const;

    /*
     * Run deposit, withdraw or transfer.
     * The words give numbers and cents.
     */
    [[nodiscard]] std::string changeMoney(const std::string &command, std::istringstream &words);

    /*
     * Get the line that shows one account.
     */
    [[nodiscard]] std::string getAccountText(const Account::Account &account) const;

    /*
     * Get the sentence for a result.
     */
    [[nodiscard]] std::string getResultText(const Account::ResultType result) const;

private:
    Bank::Bank bank; // the accounts
};

} // namespace bank::Terminal

#endif // BANK_TERMINAL_H
