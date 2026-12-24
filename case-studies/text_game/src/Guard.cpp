#include "../include/Guard.h"

namespace text_game::Guard {

Guard::Guard(const std::string &item)
    : Character::Character("Guard")
    , wanted(item)
{}

std::string Guard::talk(const std::set<std::string> &items)
{
    // count is 0 when the item is missing
    if (items.count(this->wanted) == 0) {
        return this->getName() + ": I am looking for the " + this->wanted + ".";
    }

    return this->getName() + ": Good, you have the " + this->wanted + ".";
}

} // namespace text_game::Guard
