#include "../include/Merchant.h"

namespace text_game::Merchant {

Merchant::Merchant()
    : Character::Character("Merchant")
    , visited(false)
{}

// the items have no name here, because a merchant does not look at them
std::string Merchant::talk(const std::set<std::string> &)
{
    // only the first visit finds false
    if (!this->visited) {
        this->visited = true;
        return this->getName() + ": Welcome, stranger.";
    }

    return this->getName() + ": Welcome back.";
}

} // namespace text_game::Merchant
