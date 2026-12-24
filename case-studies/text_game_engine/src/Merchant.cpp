#include "../include/Merchant.h"

namespace text_game::Merchant {

Merchant::Merchant()
    : GenericCharacter::GenericCharacter("Merchant")
    , visited(false)
{}

Merchant::~Merchant() = default;

std::string Merchant::talk([[maybe_unused]] const std::set<std::string> &items)
{
    // only the first visit finds false
    if (!this->visited) {
        this->visited = true;
        return this->getName() + ": Welcome, stranger.";
    }

    // every later visit is short
    return this->getName() + ": Welcome back.";
}

} // namespace text_game::Merchant
