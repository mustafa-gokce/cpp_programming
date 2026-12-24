#include <iostream>
#include <memory>
#include <vector>

#include "include/Circle.h"
#include "include/Rectangle.h"

/*
 * Print the name and the area of a shape.
 */
void printArea(const shapes::Shape &shape);

int main()
{
    // one list for every kind of shape
    std::vector<std::unique_ptr<shapes::Shape>> allShapes;
    allShapes.push_back(std::make_unique<shapes::Rectangle>(3.0, 4.0));
    allShapes.push_back(std::make_unique<shapes::Circle>(2.0));

    // the same call for each object
    for (const std::unique_ptr<shapes::Shape> &shape : allShapes) {
        printArea(*shape);
    }

    std::cout << "total area: " << shapes::getTotalArea(allShapes) << '\n';
}

void printArea(const shapes::Shape &shape)
{
    // the object decides which getArea runs
    std::cout << shape.getName() << ": " << shape.getArea() << '\n';
}
