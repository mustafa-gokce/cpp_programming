#ifndef TEXT_GAME_MERCHANT_H
#define TEXT_GAME_MERCHANT_H

#include <set>
#include <string>

#include "../include/Character.h"

namespace text_game::Merchant {

// a merchant remembers the player
class Merchant final : public Character::Character
{
public:
    /*
     * Start before the first visit.
     */
    Merchant();

public:
    /*
     * Greet the player.
     * A later visit gets another greeting.
     */
    [[nodiscard]] std::string talk(const std::set<std::string> &items);

private:
    bool visited; // the player was here before
};

} // namespace text_game::Merchant

#endif // TEXT_GAME_MERCHANT_H
