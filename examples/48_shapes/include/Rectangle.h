#ifndef SHAPES_RECTANGLE_H
#define SHAPES_RECTANGLE_H

#include "Shape.h"

namespace shapes {

// a rectangle is a shape
class Rectangle : public Shape
{
public:
    /*
     * Create a rectangle with its sides.
     */
    explicit Rectangle(double width, double height);

    /*
     * Print that the rectangle ends.
     */
    ~Rectangle();

public:
    /*
     * Get the area.
     */
    [[nodiscard]] double getArea() const override;

private:
    double width;  // one side
    double height; // other side
};

} // namespace shapes

#endif // SHAPES_RECTANGLE_H
