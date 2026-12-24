#include "../include/GenericShape.h"

#include <iostream>
#include <numeric>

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

double getTotalArea(const std::vector<std::unique_ptr<GenericShape>> &allShapes)
{
    // each object adds its own area
    const auto addArea = [](const double sum, const std::unique_ptr<GenericShape> &shape) {
        return sum + shape->getArea();
    };

    // expose the total area
    return std::accumulate(allShapes.cbegin(), allShapes.cend(), 0.0, addArea);
}

} // namespace shapes::GenericShape
