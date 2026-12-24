#include "../include/GenericShape.h"

#include <iostream>

namespace shapes::GenericShape {

GenericShape::GenericShape(const std::string &name)
    : name(name)
{
    // the base part is ready first
    std::cout << "start Shape\n";
}

GenericShape::~GenericShape() = default;

std::string GenericShape::getName() const
{
    // expose the name
    return this->name;
}

} // namespace shapes::GenericShape
