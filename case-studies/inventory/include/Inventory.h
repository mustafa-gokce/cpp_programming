#ifndef INVENTORY_INVENTORY_H
#define INVENTORY_INVENTORY_H

#include <map>
#include <optional>
#include <string>
#include <vector>

namespace inventory::Inventory {

/*
 * Get whether a name can be stored.
 * It is not empty and has no separator and no line break.
 */
[[nodiscard]] bool isValidName(const std::string &name);

/*
 * What we know about one item.
 */
struct Item
{
    int quantity = 0; // pieces in stock
    int minimum = 0;  // pieces we want to have
};

/*
 * Items that are found by name.
 */
class Inventory
{
public:
    /*
     * Add pieces to an item, a new name becomes a new item.
     * Refuse a wrong name, less than one piece and more than the limit.
     */
    [[nodiscard]] bool add(const std::string &name, int count);

    /*
     * Take pieces of an item from the stock.
     * Refuse an unknown name, less than one piece and more than the stock.
     */
    [[nodiscard]] bool take(const std::string &name, int count);

    /*
     * Get a copy of the item with this name.
     * An unknown name gives an empty optional.
     */
    [[nodiscard]] std::optional<Item> getItemWithName(const std::string &name) const;

    /*
     * Set both numbers of an item, a new name becomes a new item.
     * Refuse a wrong name and a number below 0 or above the limit.
     */
    [[nodiscard]] bool setItem(const std::string &name, int quantity, int minimum);

    /*
     * Get all items, sorted by name.
     */
    [[nodiscard]] const std::map<std::string, Item> &getItems() const;

    /*
     * Get the names of the items below their minimum.
     * The largest gap comes first, equal gaps are sorted by name.
     */
    [[nodiscard]] std::vector<std::string> getLowNames() const;

private:
    /*
     * Get the pieces that are missing up to the minimum.
     * The name must be one of the items.
     */
    [[nodiscard]] int getGapWithName(const std::string &name) const;

private:
    std::map<std::string, Item> items; // items by their name
};

} // namespace inventory::Inventory

#endif // INVENTORY_INVENTORY_H
