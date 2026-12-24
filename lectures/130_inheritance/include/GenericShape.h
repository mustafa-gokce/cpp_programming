#ifndef SHAPES_GENERIC_SHAPE_H
#define SHAPES_GENERIC_SHAPE_H

#include <string>

namespace shapes::GenericShape {

class GenericShape
{
public:
    /*
     * Shape with a name, the base of all shapes.
     */
    explicit GenericShape(const std::string &name);

    /*
     * Print that the base part ends.
     */
    virtual ~GenericShape();

    // delete copy constructor and copy assignment operator
    GenericShape(const GenericShape &) = delete;
    GenericShape &operator=(const GenericShape &) = delete;

    // delete move constructor and move assignment operator
    GenericShape(GenericShape &&) = delete;
    GenericShape &operator=(GenericShape &&) = delete;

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
    const std::string name; // kind of shape
};

} // namespace shapes::GenericShape

#endif // SHAPES_GENERIC_SHAPE_H
