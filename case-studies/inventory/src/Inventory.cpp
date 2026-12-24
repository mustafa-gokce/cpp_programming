#include "../include/Inventory.h"

#include <algorithm>

namespace inventory::Inventory {

bool isValidName(const std::string &name)
{
    // a ; splits a line, a line break ends it
    return !name.empty() && name.find(';') == std::string::npos
           && name.find('\n') == std::string::npos;
}

bool Inventory::add(const std::string &name, const int count)
{
    // check the input before the map changes
    if (!isValidName(name) || count <= 0 || count > MAXIMUM_QUANTITY) {
        return false;
    }

    // [] finds the item or makes one with 0 pieces
    Item &item = this->items[name];

    // the sum must not pass the limit
    if (count > MAXIMUM_QUANTITY - item.quantity) {
        return false;
    }

    item.quantity += count;
    return true;
}

bool Inventory::take(const std::string &name, const int count)
{
    // a negative count would add pieces
    if (count <= 0) {
        return false;
    }

    // end means that the name is not there
    const std::map<std::string, Item>::iterator found = this->items.find(name);
    if (found == this->items.end()) {
        return false;
    }

    // never more than the stock
    if (count > found->second.quantity) {
        return false;
    }

    // the item stays, also with 0 pieces
    found->second.quantity -= count;
    return true;
}

bool Inventory::setItem(const std::string &name, const int quantity, const int minimum)
{
    // check all three before the map changes
    if (!isValidName(name) || quantity < 0 || quantity > MAXIMUM_QUANTITY) {
        return false;
    }
    if (minimum < 0 || minimum > MAXIMUM_QUANTITY) {
        return false;
    }

    // a known item is replaced
    this->items[name] = Item{quantity, minimum};
    return true;
}

std::optional<Item> Inventory::getItem(const std::string &name) const
{
    // find never adds a name
    const std::map<std::string, Item>::const_iterator found = this->items.find(name);
    if (found == this->items.end()) {
        return std::nullopt;
    }

    // the caller gets a copy of the item
    return found->second;
}

const std::map<std::string, Item> &Inventory::getItems() const
{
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

    // [this] lets the lambda call getGap
    const auto isBefore = [this](const std::string &first, const std::string &second) {
        const int firstGap = this->getGap(first);
        const int secondGap = this->getGap(second);
        if (firstGap == secondGap) {
            return first < second;
        }
        return firstGap > secondGap;
    };

    std::sort(names.begin(), names.end(), isBefore);
    return names;
}

int Inventory::getGap(const std::string &name) const
{
    // at reads and never adds a name
    const Item &item = this->items.at(name);
    return item.minimum - item.quantity;
}

} // namespace inventory::Inventory
