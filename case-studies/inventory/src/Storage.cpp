#include "../include/Storage.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <system_error>

namespace inventory::Storage {

void write(std::ostream &output, const Inventory::Inventory &inventory)
{
    // the map gives the items sorted by name
    for (const auto &[name, item] : inventory.getItems()) {
        output << name << ';' << item.quantity << ';' << item.minimum << '\n';
    }
}

std::optional<int> getNumber(const std::string &text)
{
    std::istringstream input(text);

    // fails without a number at the start, or if it is too large
    int number = 0;
    if (!(input >> number)) {
        return std::nullopt;
    }

    // one more character means: not only a number
    char rest = ' ';
    if (input >> rest) {
        return std::nullopt;
    }

    return number;
}

bool readItem(const std::string &line, Inventory::Inventory &inventory)
{
    // getline gives no part after a ; at the end
    if (!line.empty() && line.back() == ';') {
        return false;
    }

    // a ; ends each part
    std::istringstream parts(line);
    std::string name;
    std::string quantityText;
    std::string minimumText;
    std::getline(parts, name, ';');
    std::getline(parts, quantityText, ';');
    std::getline(parts, minimumText, ';');

    // after the third ; comes nothing
    std::string rest;
    if (std::getline(parts, rest)) {
        return false;
    }

    // a missing part gives no number
    const std::optional<int> quantity = getNumber(quantityText);
    const std::optional<int> minimum = getNumber(minimumText);
    if (!quantity.has_value() || !minimum.has_value()) {
        return false;
    }

    // never replace an earlier line
    if (inventory.getItem(name).has_value()) {
        return false;
    }

    // setItem checks name and limits
    return inventory.setItem(name, quantity.value(), minimum.value());
}

std::optional<int> read(std::istream &input, Inventory::Inventory &inventory)
{
    // count the lines from 1
    int lineNumber = 0;
    std::string line;
    while (std::getline(input, line)) {
        ++lineNumber;

        // stop at the first wrong line
        if (!readItem(line, inventory)) {
            return lineNumber;
        }
    }

    // no line was wrong
    return std::nullopt;
}

bool save(const std::string &path, const Inventory::Inventory &inventory)
{
    // the old file is not touched while we write
    const std::string newPath = path + ".new";
    std::ofstream output(newPath);
    if (!output) {
        return false;
    }
    write(output, inventory);

    // closing writes the rest, a failure shows in the stream
    output.close();
    std::error_code error;
    if (!output) {
        std::filesystem::remove(newPath, error);
        return false;
    }

    // the new file takes the place of the old one
    std::filesystem::rename(newPath, path, error);
    if (error) {
        std::filesystem::remove(newPath, error);
        return false;
    }
    return true;
}

} // namespace inventory::Storage
