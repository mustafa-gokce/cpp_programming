#ifndef SHAPES_CIRCLE_H
#define SHAPES_CIRCLE_H

#include <memory>
#include <vector>

#include "../include/GenericShape.h"

namespace shapes::Circle {

class Circle final : public GenericShape::GenericShape
{
public:
    /*
     * Circle with its radius.
     */
    explicit Circle(double radius);

    /*
     * Print that the circle ends.
     */
    ~Circle() final;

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
    [[nodiscard]] double getArea() const final;

    /*
     * Get the radius.
     * Only a circle has one.
     */
    [[nodiscard]] double getRadius() const;

private:
    const double radius; // distance from the middle to the edge
};

/*
 * Get the largest radius of all circles in the list.
 * It is zero when there is no circle.
 */
[[nodiscard]]
double getLargestRadius(const std::vector<std::unique_ptr<GenericShape::GenericShape>> &allShapes);

} // namespace shapes::Circle

#endif // SHAPES_CIRCLE_H
