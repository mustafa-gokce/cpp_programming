#ifndef TEXT_GAME_GUARD_H
#define TEXT_GAME_GUARD_H

#include <set>
#include <string>

#include "../include/GenericCharacter.h"

namespace text_game::Guard {

class Guard final : public GenericCharacter::GenericCharacter
{
public:
    /*
     * Guard that looks for one item.
     */
    explicit Guard(const std::string &item);
    ~Guard() final;

    // delete copy constructor and copy assignment operator
    Guard(const Guard &) = delete;
    Guard &operator=(const Guard &) = delete;

    // delete move constructor and move assignment operator
    Guard(Guard &&) = delete;
    Guard &operator=(Guard &&) = delete;

public:
    /*
     * Say whether the player has the item.
     */
    [[nodiscard]] std::string talk(const std::set<std::string> &items) final;

private:
    const std::string wanted; // name of the item that the guard looks for
};

} // namespace text_game::Guard

#endif // TEXT_GAME_GUARD_H
