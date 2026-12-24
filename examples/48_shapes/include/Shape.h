#ifndef SHAPES_SHAPE_H
#define SHAPES_SHAPE_H

#include <string>

namespace shapes {

// base class: what every shape has
class Shape
{
public:
    /*
     * Create the part that all shapes share.
     */
    explicit Shape(const std::string &name);

    /*
     * Print that the base part ends.
     */
    virtual ~Shape();

public:
    /*
     * Get the name.
     */
    [[nodiscard]] std::string getName() const;

    /*
     * Get the area, a derived class can replace this function.
     */
    [[nodiscard]] virtual double getArea() const;

private:
    std::string name; // kind of shape
};

} // namespace shapes

#endif // SHAPES_SHAPE_H
