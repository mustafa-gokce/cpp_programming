#include "../include/Guard.h"

namespace text_game::Guard {

Guard::Guard(const std::string &item)
    : GenericCharacter::GenericCharacter("Guard")
    , wanted(item)
{}

Guard::~Guard() = default;

std::string Guard::talk(const std::set<std::string> &items)
{
    // player must have the item, count is 0 without it
    if (items.count(this->wanted) == 0) {
        return this->getName() + ": I am looking for the " + this->wanted + ".";
    }

    // the player has the item
    return this->getName() + ": Good, you have the " + this->wanted + ".";
}

} // namespace text_game::Guard
