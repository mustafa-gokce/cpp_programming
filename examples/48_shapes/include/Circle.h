#ifndef SHAPES_CIRCLE_H
#define SHAPES_CIRCLE_H

#include "Shape.h"

namespace shapes {

// a circle is a shape
class Circle : public Shape
{
public:
    /*
     * Create a circle with its radius.
     */
    explicit Circle(double radius);

    /*
     * Print that the circle ends.
     */
    ~Circle();

public:
    /*
     * Get the area.
     */
    [[nodiscard]] double getArea() const override;

private:
    double radius; // middle to edge
};

} // namespace shapes

#endif // SHAPES_CIRCLE_H
