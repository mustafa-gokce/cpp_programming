#include "../include/Storage.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <system_error>

#include "../include/Settings.h"

namespace inventory::Storage {

void write(std::ostream &output, const Inventory::Inventory &inventory)
{
    // the map gives the items sorted by name
    for (const auto &[name, item] : inventory.getItems()) {
        output << name << Settings::SEPARATOR << item.quantity;
        output << Settings::SEPARATOR << item.minimum << '\n';
    }
}

std::optional<int> getNumber(const std::string &text)
{
    // read from the text as from the keyboard
    std::istringstream input(text);

    // text must start with a number, a too large one is refused too
    int number = 0;
    if (!(input >> number)) {
        return std::nullopt;
    }

    // nothing must follow the number
    char rest = ' ';
    if (input >> rest) {
        return std::nullopt;
    }

    // expose the number
    return number;
}

bool readItem(const std::string &line, Inventory::Inventory &inventory)
{
    // line must not end with a separator, because getline gives no part after it
    if (!line.empty() && line.back() == Settings::SEPARATOR) {
        return false;
    }

    // a separator ends each part
    std::istringstream parts(line);
    std::string name;
    std::string quantityAsString;
    std::string minimumAsString;
    std::getline(parts, name, Settings::SEPARATOR);
    std::getline(parts, quantityAsString, Settings::SEPARATOR);
    std::getline(parts, minimumAsString, Settings::SEPARATOR);

    // nothing must come after the third part
    std::string rest;
    if (std::getline(parts, rest)) {
        return false;
    }

    // quantity and minimum must be numbers, a missing part is none
    const std::optional<int> quantity = getNumber(quantityAsString);
    const std::optional<int> minimum = getNumber(minimumAsString);
    if (!quantity.has_value() || !minimum.has_value()) {
        return false;
    }

    // name must be new, an earlier line is never replaced
    if (inventory.getItemWithName(name).has_value()) {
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

        // line must be right, the first wrong one ends the reading
        if (!readItem(line, inventory)) {
            return lineNumber;
        }
    }

    // no line was wrong
    return std::nullopt;
}

bool save(const std::string &path, const Inventory::Inventory &inventory)
{
    // new file must be open, the old one is not touched while we write
    const std::string newPath = path + ".new";
    std::ofstream output(newPath);
    if (!output) {
        return false;
    }
    write(output, inventory);

    // every item must be in the file, closing writes the rest
    output.close();
    std::error_code error;
    if (!output) {
        std::filesystem::remove(newPath, error);
        return false;
    }

    // new file must take the place of the old one
    std::filesystem::rename(newPath, path, error);
    if (error) {
        std::filesystem::remove(newPath, error);
        return false;
    }

    // the file has the new state
    return true;
}

} // namespace inventory::Storage
