#include <iostream>

#include "include/Circle.h"
#include "include/Rectangle.h"

/*
 * Print the name and the area of a shape.
 */
void printArea(const shapes::Shape &shape);

int main()
{
    // each object has a base part
    const shapes::Rectangle rectangle(3.0, 4.0);
    const shapes::Circle circle(2.0);

    // one function for both kinds of shape
    printArea(rectangle);
    printArea(circle);
}

void printArea(const shapes::Shape &shape)
{
    // the object decides which getArea runs
    std::cout << shape.getName() << ": " << shape.getArea() << '\n';
}
