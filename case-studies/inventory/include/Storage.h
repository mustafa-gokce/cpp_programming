#ifndef INVENTORY_STORAGE_H
#define INVENTORY_STORAGE_H

#include <istream>
#include <optional>
#include <ostream>
#include <string>

#include "../include/Inventory.h"

namespace inventory::Storage {

/*
 * Write each item on its own line, as name;quantity;minimum.
 * The output can be a file or a text in memory.
 */
void write(std::ostream &output, const Inventory::Inventory &inventory);

/*
 * Get the whole number that a text holds, blanks around it are allowed.
 * Any other text, and a number too large for int, give no value.
 */
[[nodiscard]] std::optional<int> getNumber(const std::string &text);

/*
 * Store the item of one line, name;quantity;minimum.
 * Refuse a wrong line and a name that is already there.
 */
[[nodiscard]] bool readItem(const std::string &line, Inventory::Inventory &inventory);

/*
 * Read one item from each line into an empty inventory.
 * Stop at the first wrong line and get its number, counted from 1.
 * No value means that no line was wrong.
 */
[[nodiscard]] std::optional<int> read(std::istream &input, Inventory::Inventory &inventory);

/*
 * Write all items into a new file, then rename it to the path.
 * When that did not work, the file at the path stays as it was.
 */
[[nodiscard]] bool save(const std::string &path, const Inventory::Inventory &inventory);

} // namespace inventory::Storage

#endif // INVENTORY_STORAGE_H
