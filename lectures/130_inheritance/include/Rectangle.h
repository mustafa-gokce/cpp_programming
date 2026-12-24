#ifndef SHAPES_RECTANGLE_H
#define SHAPES_RECTANGLE_H

#include "../include/GenericShape.h"

namespace shapes::Rectangle {

class Rectangle : public GenericShape::GenericShape
{
public:
    /*
     * Rectangle with its two sides.
     */
    explicit Rectangle(double width, double height);

    /*
     * Print that the rectangle ends.
     */
    ~Rectangle() override;

    // delete copy constructor and copy assignment operator
    Rectangle(const Rectangle &) = delete;
    Rectangle &operator=(const Rectangle &) = delete;

    // delete move constructor and move assignment operator
    Rectangle(Rectangle &&) = delete;
    Rectangle &operator=(Rectangle &&) = delete;

public:
    /*
     * Get the area.
     */
    [[nodiscard]] double getArea() const override;

private:
    const double width;  // length of one side
    const double height; // length of the other side
};

} // namespace shapes::Rectangle

#endif // SHAPES_RECTANGLE_H
