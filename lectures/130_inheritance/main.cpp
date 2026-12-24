#include <iostream>

#include "include/Circle.h"
#include "include/Rectangle.h"

int main()
{
    // each object has a base part
    const shapes::Rectangle::Rectangle rectangle(3.0, 4.0);
    const shapes::Circle::Circle circle(2.0);

    // getName comes from the base class
    std::cout << rectangle.getName() << ": " << rectangle.getArea() << '\n';
    std::cout << circle.getName() << ": " << circle.getArea() << '\n';
}
