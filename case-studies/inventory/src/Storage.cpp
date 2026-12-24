#include "../include/Storage.h"

#include "../include/Settings.h"

namespace inventory::Storage {

void write(std::ostream &output, const Inventory::Inventory &inventory)
{
    // the map gives the items sorted by name
    for (const auto &[name, item] : inventory.getItems()) {
        output << name << Settings::SEPARATOR << item.quantity;
        output << Settings::SEPARATOR << item.minimum << '\n';
    }
}

} // namespace inventory::Storage
