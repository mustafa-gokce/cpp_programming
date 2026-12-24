#include "../include/Rectangle.h"

#include <iostream>

namespace shapes::Rectangle {

Rectangle::Rectangle(const double width, const double height)
    : GenericShape::GenericShape("rectangle")
    , width(width)
    , height(height)
{
    // the base part exists already
    std::cout << "start Rectangle\n";
}

Rectangle::~Rectangle()
{
    // the base part still exists
    std::cout << "end Rectangle\n";
}

double Rectangle::getArea() const
{
    // expose the area
    return this->width * this->height;
}

} // namespace shapes::Rectangle
