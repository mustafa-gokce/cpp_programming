#include <algorithm>
#include <iostream>
#include <memory>
#include <vector>

#include "include/Circle.h"
#include "include/Rectangle.h"

/*
 * Print the name and the area of a shape.
 */
void printArea(const shapes::GenericShape::GenericShape &shape);

int main()
{
    // one list for every kind of shape
    std::vector<std::unique_ptr<shapes::GenericShape::GenericShape>> allShapes;
    allShapes.push_back(std::make_unique<shapes::Rectangle::Rectangle>(3.0, 4.0));
    allShapes.push_back(std::make_unique<shapes::Circle::Circle>(2.0));

    // the same call for each object
    std::for_each(allShapes.cbegin(),
                  allShapes.cend(),
                  [](const std::unique_ptr<shapes::GenericShape::GenericShape> &shape) {
                      printArea(*shape);
                  });

    // print what the whole list gives
    std::cout << "total area: " << shapes::GenericShape::getTotalArea(allShapes) << '\n';
    std::cout << "largest radius: " << shapes::Circle::getLargestRadius(allShapes) << '\n';
}

void printArea(const shapes::GenericShape::GenericShape &shape)
{
    // the object decides which getArea runs
    std::cout << shape.getName() << ": " << shape.getArea() << '\n';
}
