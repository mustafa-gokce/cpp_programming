#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <system_error>
#include <vector>

#include "include/Storage.h"

/*
 * Print each item below its minimum, the largest gap first.
 */
void printLow(const inventory::Inventory::Inventory &stock);

/*
 * Run low, add NAME COUNT or take NAME COUNT on the stock.
 * Print why and get false when that did not work.
 */
[[nodiscard]] bool runCommand(const std::vector<std::string> &request,
                              inventory::Inventory::Inventory &stock);

int main(int argc, char *argv[])
{
    // the words after the program name, the file comes first
    const std::vector<std::string> words(argv + 1, argv + argc);

    // FILE low, or FILE add NAME COUNT, or the same with take
    constexpr std::size_t LOW_SIZE = 2;
    constexpr std::size_t CHANGE_SIZE = 4;
    const bool isLow = words.size() == LOW_SIZE && words.at(1) == "low";
    const bool isChange = words.size() == CHANGE_SIZE
                          && (words.at(1) == "add" || words.at(1) == "take");
    if (!isLow && !isChange) {
        std::cerr << "Usage: inventory FILE low\n"
                  << "       inventory FILE add|take NAME COUNT\n";
        return 1;
    }

    // the request is what comes after the file
    const std::string path = words.front();
    const std::vector<std::string> request(words.begin() + 1, words.end());

    // only add may start a new file, never over an old one
    std::ifstream input(path);
    std::error_code error;
    if (!input && (request.front() != "add" || std::filesystem::exists(path, error))) {
        std::cerr << "Cannot open " << path << '\n';
        return 1;
    }

    // never go on with a wrong file
    inventory::Inventory::Inventory stock;
    const std::optional<int> wrongLine = inventory::Storage::read(input, stock);
    if (input.bad()) {
        // a folder can be opened on Linux, but not read
        std::cerr << "Cannot read " << path << '\n';
        return 1;
    }

    // save can only replace a file that is closed
    input.close();
    if (wrongLine.has_value()) {
        std::cerr << path << ": line " << wrongLine.value() << " is wrong\n";
        return 1;
    }

    // a refused command changes nothing
    if (!runCommand(request, stock)) {
        return 1;
    }

    // low changes nothing, so only a change is saved
    if (isChange) {
        // a failed save keeps the old file
        if (!inventory::Storage::save(path, stock)) {
            std::cerr << "Cannot write " << path << '\n';
            return 1;
        }

        // the file is written, now show the new quantity
        const std::string name = request.at(1);
        std::cout << name << ": " << stock.getItems().at(name).quantity << '\n';
    }
}

void printLow(const inventory::Inventory::Inventory &stock)
{
    // one line for each item to buy
    for (const std::string &name : stock.getLowNames()) {
        const inventory::Inventory::Item &item = stock.getItems().at(name);
        std::cout << name << ": " << item.quantity << " of " << item.minimum << '\n';
    }
}

bool runCommand(const std::vector<std::string> &request, inventory::Inventory::Inventory &stock)
{
    // low has no name and no count
    const std::string command = request.front();
    if (command == "low") {
        printLow(stock);
        return true;
    }

    // the count is typed as text
    const std::string name = request.at(1);
    const std::optional<int> count = inventory::Storage::getNumber(request.back());
    if (!count.has_value()) {
        std::cerr << "COUNT must be a whole number\n";
        return false;
    }

    // add and take say whether they could do it
    bool isDone = false;
    if (command == "add") {
        isDone = stock.add(name, count.value());
    } else {
        isDone = stock.take(name, count.value());
    }
    if (!isDone) {
        std::cerr << "This is not possible.\n";
        return false;
    }
    return true;
}
