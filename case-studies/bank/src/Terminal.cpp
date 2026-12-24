#include "../include/Terminal.h"

#include <algorithm>
#include <cstdint>
#include <optional>
#include <vector>

#include "../include/Money.h"
#include "../include/Settings.h"

namespace bank::Terminal {

std::string fromCommandType(const CommandType commandType)
{
    switch (commandType) {
    case CommandType::OPEN: {
        return "open";
    }
    case CommandType::DEPOSIT: {
        return "deposit";
    }
    case CommandType::WITHDRAW: {
        return "withdraw";
    }
    case CommandType::TRANSFER: {
        return "transfer";
    }
    case CommandType::SHOW: {
        return "show";
    }
    case CommandType::RANKING: {
        return "ranking";
    }
    case CommandType::UNKNOWN:
    default: {
        return "unknown";
    }
    }
}

CommandType toCommandType(const std::string &commandType)
{
    if (commandType == "open") {
        return CommandType::OPEN;
    }
    if (commandType == "deposit") {
        return CommandType::DEPOSIT;
    }
    if (commandType == "withdraw") {
        return CommandType::WITHDRAW;
    }
    if (commandType == "transfer") {
        return CommandType::TRANSFER;
    }
    if (commandType == "show") {
        return CommandType::SHOW;
    }
    if (commandType == "ranking") {
        return CommandType::RANKING;
    }
    return CommandType::UNKNOWN;
}

std::string Terminal::execute(const std::string &line)
{
    // the first word is the command
    std::istringstream words(line);
    std::string command;
    words >> command;
    const CommandType commandType = toCommandType(command);

    // open creates an account
    if (commandType == CommandType::OPEN) {
        // the rest of the line is the name, it must not be empty
        std::string owner;
        if (!std::getline(words >> std::ws, owner)) {
            return "Usage: open NAME";
        }

        // open the account, the other commands need its number
        const int number = this->bank.openAccount(owner);
        return "Account " + std::to_string(number) + " belongs to " + owner;
    }

    // show only reads
    if (commandType == CommandType::SHOW) {
        return this->showAccount(words);
    }

    // ranking only reads too
    if (commandType == CommandType::RANKING) {
        return this->showRanking(words);
    }

    // these commands move money
    if (commandType == CommandType::DEPOSIT || commandType == CommandType::WITHDRAW
        || commandType == CommandType::TRANSFER) {
        return this->changeMoney(commandType, words);
    }

    // no command fits, so show them all
    return "Commands: open, deposit, withdraw, transfer, show, ranking, quit";
}

std::string Terminal::showAccount(std::istringstream &words) const
{
    // one number must follow, and nothing after it
    int number = 0;
    std::string extra;
    if (!(words >> number) || words >> extra) {
        return "Usage: show NUMBER";
    }

    // account must exist
    const std::optional<Account::Account> account = this->bank.getAccountWithNumber(number);
    if (!account.has_value()) {
        return Terminal::getResultText(Account::ResultType::UNKNOWN_ACCOUNT);
    }

    // expose the account as text
    return Terminal::getAccountText(account.value());
}

std::string Terminal::showRanking(std::istringstream &words) const
{
    // nothing must follow the command
    std::string extra;
    if (words >> extra) {
        return "Usage: ranking";
    }

    // ranking must not be empty, a bank without accounts has no lines
    const std::vector<Account::Account> ranking = this->bank.getRanking();
    if (ranking.empty()) {
        return "No accounts";
    }

    // a new line between two accounts, none at the end
    std::string text;
    std::for_each(ranking.cbegin(), ranking.cend(), [&text](const Account::Account &account) {
        if (!text.empty()) {
            text += "\n";
        }
        text += Terminal::getAccountText(account);
    });

    // expose all lines as one text
    return text;
}

std::string Terminal::changeMoney(const CommandType commandType, std::istringstream &words)
{
    // a transfer has a second account
    int number = 0;
    int receiver = 0;
    words >> number;
    if (commandType == CommandType::TRANSFER) {
        words >> receiver;
    }

    // every number must be readable, after a failed read the next one fails too
    int64_t cents = 0;
    std::string extra;
    if (!(words >> cents) || words >> extra) {
        if (commandType == CommandType::TRANSFER) {
            return "Usage: transfer SENDER RECEIVER CENTS";
        }
        return "Usage: " + fromCommandType(commandType) + " NUMBER CENTS";
    }

    // amount must not be above the limit, so the balance never overflows
    if (cents > Settings::MAXIMUM_CENTS) {
        return "The limit is " + Money::getMoneyText(Settings::MAXIMUM_CENTS);
    }

    // the command chooses the call
    Account::ResultType result = Account::ResultType::UNKNOWN;
    if (commandType == CommandType::DEPOSIT) {
        result = this->bank.deposit(number, cents);
    } else if (commandType == CommandType::WITHDRAW) {
        result = this->bank.withdraw(number, cents);
    } else {
        result = this->bank.transfer(number, receiver, cents);
    }

    // expose the answer to the result
    return Terminal::getResultText(result);
}

std::string Terminal::getAccountText(const Account::Account &account)
{
    // show and ranking write the same line
    return "Account " + std::to_string(account.getNumber()) + " of " + account.getOwner() + ": "
           + Money::getMoneyText(account.getBalance());
}

std::string Terminal::getResultText(const Account::ResultType resultType)
{
    switch (resultType) {
    case Account::ResultType::DONE: {
        return "Done";
    }
    case Account::ResultType::WRONG_AMOUNT: {
        return "The amount must be above 0.00";
    }
    case Account::ResultType::NOT_ENOUGH_MONEY: {
        return "Not enough money";
    }
    case Account::ResultType::UNKNOWN_ACCOUNT: {
        return "Unknown account";
    }
    case Account::ResultType::UNKNOWN:
    default: {
        return "No result";
    }
    }
}

} // namespace bank::Terminal
