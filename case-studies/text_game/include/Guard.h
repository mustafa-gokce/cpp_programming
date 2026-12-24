#ifndef TEXT_GAME_GUARD_H
#define TEXT_GAME_GUARD_H

#include <set>
#include <string>

#include "../include/Character.h"

namespace text_game::Guard {

// a guard looks for one item
class Guard final : public Character::Character
{
public:
    /*
     * Set the item that the guard looks for.
     */
    explicit Guard(const std::string &item);

public:
    /*
     * Say whether the player has the item.
     */
    [[nodiscard]] std::string talk(const std::set<std::string> &items);

private:
    std::string wanted; // name of the item
};

} // namespace text_game::Guard

#endif // TEXT_GAME_GUARD_H
