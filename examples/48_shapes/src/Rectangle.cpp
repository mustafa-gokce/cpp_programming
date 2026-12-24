#include "../include/Rectangle.h"

#include <iostream>

namespace shapes {

Rectangle::Rectangle(const double width, const double height)
    : Shape("rectangle")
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
    return this->width * this->height;
}

} // namespace shapes
