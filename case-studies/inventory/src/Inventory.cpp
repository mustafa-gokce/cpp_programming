#include "../include/Inventory.h"

namespace inventory::Inventory {

bool Inventory::add(const std::string &name, const int count)
{
    // check the input before the map changes
    if (name.empty() || count <= 0 || count > MAXIMUM_QUANTITY) {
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

} // namespace inventory::Inventory
