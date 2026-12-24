#ifndef TEXT_GAME_MERCHANT_H
#define TEXT_GAME_MERCHANT_H

#include <set>
#include <string>

#include "../include/GenericCharacter.h"

namespace text_game::Merchant {

class Merchant final : public GenericCharacter::GenericCharacter
{
public:
    /*
     * Merchant that remembers the player.
     * A new merchant waits for the first visit.
     */
    Merchant();
    ~Merchant() final;

    // delete copy constructor and copy assignment operator
    Merchant(const Merchant &) = delete;
    Merchant &operator=(const Merchant &) = delete;

    // delete move constructor and move assignment operator
    Merchant(Merchant &&) = delete;
    Merchant &operator=(Merchant &&) = delete;

public:
    /*
     * Greet the player.
     * A later visit gets another greeting.
     */
    [[nodiscard]] std::string talk(const std::set<std::string> &items) final;

private:
    bool visited; // true when the player was here before
};

} // namespace text_game::Merchant

#endif // TEXT_GAME_MERCHANT_H
