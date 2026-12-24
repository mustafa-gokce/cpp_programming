#include "../include/Shape.h"

#include <iostream>

namespace shapes {

Shape::Shape(const std::string &name)
    : name(name)
{
    // the base part is ready first
    std::cout << "start Shape\n";
}

std::string Shape::getName() const
{
    return this->name;
}

} // namespace shapes
