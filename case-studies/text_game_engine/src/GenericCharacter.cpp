#include "../include/GenericCharacter.h"

namespace text_game::GenericCharacter {

GenericCharacter::GenericCharacter(const std::string &name)
    : name(name)
{}

GenericCharacter::~GenericCharacter() = default;

std::string GenericCharacter::getName() const
{
    // expose the name
    return this->name;
}

} // namespace text_game::GenericCharacter
