#ifndef TEXT_GAME_GENERIC_CHARACTER_H
#define TEXT_GAME_GENERIC_CHARACTER_H

#include <set>
#include <string>

namespace text_game::GenericCharacter {

class GenericCharacter
{
public:
    /*
     * Someone in a room, the base of all characters.
     * A copy would lose the derived part, so there is none.
     */
    explicit GenericCharacter(const std::string &name);
    virtual ~GenericCharacter();

    // delete copy constructor and copy assignment operator
    GenericCharacter(const GenericCharacter &) = delete;
    GenericCharacter &operator=(const GenericCharacter &) = delete;

    // delete move constructor and move assignment operator
    GenericCharacter(GenericCharacter &&) = delete;
    GenericCharacter &operator=(GenericCharacter &&) = delete;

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
    const std::string name; // name of the character, shown before its answer
};

} // namespace text_game::GenericCharacter

#endif // TEXT_GAME_GENERIC_CHARACTER_H
