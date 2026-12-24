#ifndef INVENTORY_SETTINGS_H
#define INVENTORY_SETTINGS_H

namespace inventory::Settings {

/*
 * Limits of one item.
 */
constexpr int MAXIMUM_QUANTITY = 1000000; // most pieces that one item can have

/*
 * Text form of the items.
 */
constexpr char SEPARATOR = ';'; // mark between the parts of a line

} // namespace inventory::Settings

#endif // INVENTORY_SETTINGS_H
