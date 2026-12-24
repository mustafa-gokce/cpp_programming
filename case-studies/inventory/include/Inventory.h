#ifndef INVENTORY_INVENTORY_H
#define INVENTORY_INVENTORY_H

#include <map>
#include <optional>
#include <string>

namespace inventory::Inventory {

// most pieces that one item can have
constexpr int MAXIMUM_QUANTITY = 1000000;

// what we know about one item
struct Item
{
    int quantity; // pieces in stock
};

// items that are found by name
class Inventory
{
public:
    /*
     * Add pieces to an item, a new name becomes a new item.
     * Refuse an empty name, less than one piece and more than the limit.
     */
    [[nodiscard]] bool add(const std::string &name, const int count);

    /*
     * Take pieces of an item from the stock.
     * Refuse an unknown name, less than one piece and more than the stock.
     */
    [[nodiscard]] bool take(const std::string &name, const int count);

    /*
     * Get a copy of the item with this name.
     * An unknown name gives an empty optional.
     */
    [[nodiscard]] std::optional<Item> getItem(const std::string &name) const;

private:
    std::map<std::string, Item> items; // name, item
};

} // namespace inventory::Inventory

#endif // INVENTORY_INVENTORY_H
