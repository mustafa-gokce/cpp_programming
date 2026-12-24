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

double getTotalArea(const std::vector<std::unique_ptr<Shape>> &allShapes)
{
    // each object adds its own area
    double total = 0.0;
    for (const std::unique_ptr<Shape> &shape : allShapes) {
        total += shape->getArea();
    }
    return total;
}

} // namespace shapes
