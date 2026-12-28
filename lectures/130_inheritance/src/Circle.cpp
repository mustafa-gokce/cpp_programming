#include "../include/Circle.h"

#include <algorithm>
#include <iostream>

namespace shapes::Circle {

Circle::Circle(const double radius)
    : GenericShape::GenericShape("circle")
    , radius(radius)
{
    // the base part exists already
    std::cout << "start Circle\n";
}

Circle::~Circle()
{
    // the base part still exists
    std::cout << "end Circle\n";
}

double Circle::getArea() const
{
    // area of a circle: pi * r * r
    static constexpr double pi = 3.14159;
    return pi * this->radius * this->radius;
}

double Circle::getRadius() const
{
    // expose the radius
    return this->radius;
}

double getLargestRadius(const std::vector<std::unique_ptr<GenericShape::GenericShape>> &allShapes)
{
    // iterate over the shapes, zero stays when the list has no circle
    double largest = 0.0;
    const auto keepLarger = [&largest](const std::unique_ptr<GenericShape::GenericShape> &shape) {
        // only a circle has a radius
        const Circle *circle = dynamic_cast<const Circle *>(shape.get());
        if (circle != nullptr) {
            largest = std::max(largest, circle->getRadius());
        }
    };
    std::for_each(allShapes.cbegin(), allShapes.cend(), keepLarger);

    // expose the largest radius
    return largest;
}

} // namespace shapes::Circle
