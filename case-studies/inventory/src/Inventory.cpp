#include "../include/Inventory.h"

#include "../include/Settings.h"

namespace inventory::Inventory {

bool Inventory::add(const std::string &name, const int count)
{
    // name must not be empty
    if (name.empty()) {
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

} // namespace inventory::Inventory
