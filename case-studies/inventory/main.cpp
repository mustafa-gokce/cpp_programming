#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <system_error>
#include <vector>

#include "include/Command.h"
#include "include/Settings.h"
#include "include/Storage.h"

/*
 * Load the items of the file into an empty stock.
 * Print why and get false when that did not work.
 */
[[nodiscard]] bool loadStock(const std::string &path,
                             inventory::Command::CommandType commandType,
                             inventory::Inventory::Inventory &stock);

/*
 * Print each item below its minimum, the largest gap first.
 */
void printLow(const inventory::Inventory::Inventory &stock);

/*
 * Get the pieces of the item with this name, an unknown name has none.
 */
[[nodiscard]] int getQuantityWithName(const inventory::Inventory::Inventory &stock,
                                      const std::string &name);

/*
 * Run low, add NAME COUNT or take NAME COUNT on the stock.
 * Print why and get false when that did not work.
 */
[[nodiscard]] bool runCommand(inventory::Command::CommandType commandType,
                              const std::vector<std::string> &request,
                              inventory::Inventory::Inventory &stock);

int main(int argc, char *argv[])
{
    // words after the program name must be a call, the file comes first
    const std::vector<std::string> words(argv + 1, argv + argc);
    if (!inventory::Command::isValidCall(words)) {
        std::cerr << "Usage: inventory FILE low\n"
                  << "       inventory FILE add|take NAME COUNT\n";
        return 1;
    }

    // the request is what comes after the file
    const std::string path = words.front();
    const std::vector<std::string> request(words.cbegin() + 1, words.cend());
    const inventory::Command::CommandType commandType = inventory::Command::toCommandType(
        request.front());

    // file must be loaded, never go on with a wrong one
    inventory::Inventory::Inventory stock;
    if (!loadStock(path, commandType, stock)) {
        return 1;
    }

    // command must have worked, a refused one changes nothing
    if (!runCommand(commandType, request, stock)) {
        return 1;
    }

    // low changes nothing, so only a change is saved
    if (commandType != inventory::Command::CommandType::LOW) {
        // file must be saved, a failed save keeps the old one
        if (!inventory::Storage::save(path, stock)) {
            std::cerr << "Cannot write " << path << '\n';
            return 1;
        }

        // the file is written, now show the new quantity
        const std::string name = request.at(1);
        std::cout << name << ": " << getQuantityWithName(stock, name) << '\n';
    }
}

bool loadStock(const std::string &path,
               const inventory::Command::CommandType commandType,
               inventory::Inventory::Inventory &stock)
{
    // file must be open, only add may start a new one, never over an old one
    std::ifstream input(path);
    std::error_code error;
    if (!input
        && (commandType != inventory::Command::CommandType::ADD
            || std::filesystem::exists(path, error))) {
        std::cerr << "Cannot open " << path << '\n';
        return false;
    }

    // file must be readable, a folder can be opened on Linux, but not read
    const std::optional<int> wrongLine = inventory::Storage::read(input, stock);
    if (input.bad()) {
        std::cerr << "Cannot read " << path << '\n';
        return false;
    }

    // every line must be right
    if (wrongLine.has_value()) {
        std::cerr << path << ": line " << wrongLine.value() << " is wrong\n";
        return false;
    }

    // the stock has all items of the file
    return true;
}

void printLow(const inventory::Inventory::Inventory &stock)
{
    // one line for each item to buy
    const std::vector<std::string> names = stock.getLowNames();
    std::for_each(names.cbegin(), names.cend(), [&stock](const std::string &name) {
        const inventory::Inventory::Item &item = stock.getItems().at(name);
        std::cout << name << ": " << item.quantity << " of " << item.minimum << '\n';
    });
}

int getQuantityWithName(const inventory::Inventory::Inventory &stock, const std::string &name)
{
    // name must be known, an unknown one has no pieces
    const std::optional<inventory::Inventory::Item> item = stock.getItemWithName(name);
    if (!item.has_value()) {
        return 0;
    }

    // expose the quantity
    return item.value().quantity;
}

bool runCommand(const inventory::Command::CommandType commandType,
                const std::vector<std::string> &request,
                inventory::Inventory::Inventory &stock)
{
    // low has no name and no count
    if (commandType == inventory::Command::CommandType::LOW) {
        printLow(stock);
        return true;
    }

    // count must be a whole number above zero, it is typed as text
    const std::string name = request.at(1);
    const std::optional<int> count = inventory::Storage::getNumber(request.back());
    if (!count.has_value() || count.value() <= 0) {
        std::cerr << "COUNT must be a whole number, 1 or more\n";
        return false;
    }

    // add must keep the limits of an item
    if (commandType == inventory::Command::CommandType::ADD && !stock.add(name, count.value())) {
        std::cerr << "An item needs a NAME without " << inventory::Settings::SEPARATOR
                  << " and has at most " << inventory::Settings::MAXIMUM_QUANTITY << " pieces\n";
        return false;
    }

    // take must find enough pieces
    if (commandType == inventory::Command::CommandType::TAKE && !stock.take(name, count.value())) {
        std::cerr << "Not enough " << name << ", only " << getQuantityWithName(stock, name)
                  << " in stock\n";
        return false;
    }

    // the stock has changed
    return true;
}
