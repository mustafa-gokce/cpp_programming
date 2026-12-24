#include "../include/Terminal.h"

#include <cstdint>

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

    // both commands need two numbers
    if (commandType == CommandType::DEPOSIT || commandType == CommandType::WITHDRAW) {
        return this->changeMoney(commandType, words);
    }

    // no command fits, so show them all
    return "Commands: open, deposit, withdraw";
}

std::string Terminal::changeMoney(const CommandType commandType, std::istringstream &words)
{
    // two numbers must follow, and nothing after them
    int number = 0;
    int64_t cents = 0;
    std::string extra;
    if (!(words >> number >> cents) || words >> extra) {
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
    } else {
        result = this->bank.withdraw(number, cents);
    }

    // expose the answer to the result
    return Terminal::getResultText(result);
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
