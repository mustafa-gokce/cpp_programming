#include "../include/Circle.h"

#include <iostream>

namespace shapes {

Circle::Circle(const double radius)
    : Shape("circle")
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
    constexpr double PI = 3.14159;
    return PI * this->radius * this->radius;
}

} // namespace shapes
