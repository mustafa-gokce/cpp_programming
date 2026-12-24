#ifndef TEXT_GAME_CHARACTER_H
#define TEXT_GAME_CHARACTER_H

#include <set>
#include <string>

namespace text_game::Character {

// base class: someone in a room
class Character
{
public:
    /*
     * Set the name of the character.
     */
    explicit Character(const std::string &name);

    /*
     * Destroy the character.
     * Virtual, so derived parts end too.
     */
    virtual ~Character() = default;

public:
    // a copy would lose the derived part
    Character(const Character &other) = delete;
    Character &operator=(const Character &other) = delete;

    // moving would lose it too
    Character(Character &&other) = delete;
    Character &operator=(Character &&other) = delete;

public:
    /*
     * Get the name.
     */
    [[nodiscard]] std::string getName() const;

    /*
     * Answer the player, who has these items.
     * Each derived class defines it.
     */
    [[nodiscard]] virtual std::string talk(const std::set<std::string> &items) = 0;

private:
    std::string name; // shown before the answer
};

} // namespace text_game::Character

#endif // TEXT_GAME_CHARACTER_H
