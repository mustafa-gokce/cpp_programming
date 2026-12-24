#include "../include/Terminal.h"

#include <cstdint>
#include <optional>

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

    // show only reads
    if (command == "show") {
        return this->showAccount(words);
    }

    // these commands move money
    if (command == "deposit" || command == "withdraw" || command == "transfer") {
        return this->changeMoney(command, words);
    }

    return "Commands: open, deposit, withdraw, transfer, show, quit";
}

std::string Terminal::showAccount(std::istringstream &words)
{
    // one number and nothing after it
    int number = 0;
    std::string extra;
    if (!(words >> number) || words >> extra) {
        return "Usage: show NUMBER";
    }

    // the bank may have no such account
    const std::optional<Account::Account> account = this->bank.getAccountWithNumber(number);
    if (!account.has_value()) {
        return this->getResultText(Account::ResultType::UNKNOWN_ACCOUNT);
    }

    return "Account " + std::to_string(number) + " of " + account.value().getOwner() + ": "
           + Money::getMoneyText(account.value().getBalance());
}

std::string Terminal::changeMoney(const std::string &command, std::istringstream &words)
{
    // a transfer has a second account
    int number = 0;
    int receiver = 0;
    words >> number;
    if (command == "transfer") {
        words >> receiver;
    }

    // after a failed read the next one fails too
    int64_t cents = 0;
    std::string extra;
    if (!(words >> cents) || words >> extra) {
        if (command == "transfer") {
            return "Usage: transfer SENDER RECEIVER CENTS";
        }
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
    } else if (command == "withdraw") {
        result = this->bank.withdraw(number, cents);
    } else {
        result = this->bank.transfer(number, receiver, cents);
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
