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
     * Run deposit, withdraw or transfer.
     * The words give numbers and cents.
     */
    [[nodiscard]] std::string changeMoney(const std::string &command, std::istringstream &words);

    /*
     * Get the sentence for a result.
     */
    [[nodiscard]] std::string getResultText(const Account::ResultType result) const;

private:
    Bank::Bank bank; // the accounts
};

} // namespace bank::Terminal

#endif // BANK_TERMINAL_H
