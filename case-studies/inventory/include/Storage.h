#ifndef INVENTORY_STORAGE_H
#define INVENTORY_STORAGE_H

#include <ostream>

#include "../include/Inventory.h"

namespace inventory::Storage {

/*
 * Write each item on its own line, as name;quantity;minimum.
 * The output can be a file or a text in memory.
 */
void write(std::ostream &output, const Inventory::Inventory &inventory);

} // namespace inventory::Storage

#endif // INVENTORY_STORAGE_H
