#ifndef SHAPES_CIRCLE_H
#define SHAPES_CIRCLE_H

#include "../include/GenericShape.h"

namespace shapes::Circle {

class Circle : public GenericShape::GenericShape
{
public:
    /*
     * Circle with its radius.
     */
    explicit Circle(double radius);

    /*
     * Print that the circle ends.
     */
    ~Circle() override;

    // delete copy constructor and copy assignment operator
    Circle(const Circle &) = delete;
    Circle &operator=(const Circle &) = delete;

    // delete move constructor and move assignment operator
    Circle(Circle &&) = delete;
    Circle &operator=(Circle &&) = delete;

public:
    /*
     * Get the area.
     */
    [[nodiscard]] double getArea() const override;

private:
    const double radius; // distance from the middle to the edge
};

} // namespace shapes::Circle

#endif // SHAPES_CIRCLE_H
