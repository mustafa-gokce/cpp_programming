#include "../include/Storage.h"

namespace inventory::Storage {

void write(std::ostream &output, const Inventory::Inventory &inventory)
{
    // the map gives the items sorted by name
    for (const auto &[name, item] : inventory.getItems()) {
        output << name << ';' << item.quantity << ';' << item.minimum << '\n';
    }
}

} // namespace inventory::Storage
