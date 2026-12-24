#include "../include/Inventory.h"

#include <algorithm>

#include "../include/Settings.h"

namespace inventory::Inventory {

bool isValidName(const std::string &name)
{
    // a separator splits a line, a line break ends it
    return !name.empty() && name.find(Settings::SEPARATOR) == std::string::npos
           && name.find('\n') == std::string::npos;
}

bool Inventory::add(const std::string &name, const int count)
{
    // name must be valid
    if (!isValidName(name)) {
        return false;
    }

    // count must be positive and within the limit
    if (count <= 0 || count > Settings::MAXIMUM_QUANTITY) {
        return false;
    }

    // [] finds the item or makes one with 0 pieces
    Item &item = this->items[name];

    // the sum must not pass the limit
    if (count > Settings::MAXIMUM_QUANTITY - item.quantity) {
        return false;
    }

    // with & it is the item in the map, not a copy
    item.quantity += count;

    // the pieces are in the stock
    return true;
}

bool Inventory::take(const std::string &name, const int count)
{
    // count must be positive, a negative one would add pieces
    if (count <= 0) {
        return false;
    }

    // name must be known, end means that it is not there
    const std::map<std::string, Item>::iterator iterator = this->items.find(name);
    if (iterator == this->items.end()) {
        return false;
    }

    // stock must have so many pieces
    if (count > iterator->second.quantity) {
        return false;
    }

    // the item stays, also with 0 pieces
    iterator->second.quantity -= count;

    // the pieces have left the stock
    return true;
}

std::optional<Item> Inventory::getItemWithName(const std::string &name) const
{
    // name must be known, find never adds one
    const std::map<std::string, Item>::const_iterator iterator = this->items.find(name);
    if (iterator == this->items.cend()) {
        return std::nullopt;
    }

    // the caller gets a copy of the item
    return iterator->second;
}

bool Inventory::setItem(const std::string &name, const int quantity, const int minimum)
{
    // name must be valid
    if (!isValidName(name)) {
        return false;
    }

    // quantity must be within the limits
    if (quantity < 0 || quantity > Settings::MAXIMUM_QUANTITY) {
        return false;
    }

    // minimum must be within the limits
    if (minimum < 0 || minimum > Settings::MAXIMUM_QUANTITY) {
        return false;
    }

    // a known item is replaced
    this->items[name] = Item{quantity, minimum};

    // the item has its new numbers
    return true;
}

const std::map<std::string, Item> &Inventory::getItems() const
{
    // expose the items
    return this->items;
}

std::vector<std::string> Inventory::getLowNames() const
{
    // collect the names below their minimum
    std::vector<std::string> names;
    for (const auto &[name, item] : this->items) {
        if (item.quantity < item.minimum) {
            names.push_back(name);
        }
    }

    // [this] lets the lambda call getGapWithName
    const auto isBefore = [this](const std::string &first, const std::string &second) {
        const int firstGap = this->getGapWithName(first);
        const int secondGap = this->getGapWithName(second);
        if (firstGap == secondGap) {
            return first < second;
        }
        return firstGap > secondGap;
    };

    // std::sort asks isBefore which of two comes first
    std::sort(names.begin(), names.end(), isBefore);

    // expose the names, the largest gap first
    return names;
}

int Inventory::getGapWithName(const std::string &name) const
{
    // at reads and never adds a name
    const Item &item = this->items.at(name);
    return item.minimum - item.quantity;
}

} // namespace inventory::Inventory
