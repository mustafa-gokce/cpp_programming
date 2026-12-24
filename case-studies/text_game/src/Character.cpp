#include "../include/Character.h"

namespace text_game::Character {

Character::Character(const std::string &name)
    : name(name)
{}

std::string Character::getName() const
{
    return this->name;
}

} // namespace text_game::Character
