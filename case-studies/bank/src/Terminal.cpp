#include "../include/Terminal.h"

#include <cstdint>

#include "../include/Money.h"

namespace bank::Terminal {

std::string Terminal::execute(const std::string &line)
{
    // the first word is the command
    std::istringstream words(line);
    std::string command;
    words >> command;

    // the rest of the line is the name
    if (command == "open") {
        std::string owner;
        if (!std::getline(words >> std::ws, owner)) {
            return "Usage: open NAME";
        }
        const int number = this->bank.openAccount(owner);
        return "Account " + std::to_string(number) + " belongs to " + owner;
    }

    // both commands need two numbers
    if (command == "deposit" || command == "withdraw") {
        return this->changeMoney(command, words);
    }

    return "Commands: open, deposit, withdraw";
}

std::string Terminal::changeMoney(const std::string &command, std::istringstream &words)
{
    // two numbers and nothing after them
    int number = 0;
    int64_t cents = 0;
    std::string extra;
    if (!(words >> number >> cents) || words >> extra) {
        return "Usage: " + command + " NUMBER CENTS";
    }

    // a limit keeps the balance from overflowing
    constexpr int64_t MAXIMUM_CENTS = 100000000;
    if (cents > MAXIMUM_CENTS) {
        return "The limit is " + Money::getMoneyText(MAXIMUM_CENTS);
    }

    // the command chooses the call
    Account::ResultType result = Account::ResultType::UNKNOWN;
    if (command == "deposit") {
        result = this->bank.deposit(number, cents);
    } else {
        result = this->bank.withdraw(number, cents);
    }

    return this->getResultText(result);
}

std::string Terminal::getResultText(const Account::ResultType result) const
{
    // the switch fills in the sentence
    std::string text;

    // one case for each result
    switch (result) {
    case Account::ResultType::UNKNOWN: {
        text = "No result";
        break;
    }
    case Account::ResultType::DONE: {
        text = "Done";
        break;
    }
    case Account::ResultType::WRONG_AMOUNT: {
        text = "Wrong amount";
        break;
    }
    case Account::ResultType::NOT_ENOUGH_MONEY: {
        text = "Not enough money";
        break;
    }
    case Account::ResultType::UNKNOWN_ACCOUNT: {
        text = "Unknown account";
        break;
    }
    }

    return text;
}

} // namespace bank::Terminal
