#include "../include/Circle.h"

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

} // namespace shapes::Circle
