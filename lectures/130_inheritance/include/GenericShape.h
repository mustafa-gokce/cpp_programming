#ifndef SHAPES_GENERIC_SHAPE_H
#define SHAPES_GENERIC_SHAPE_H

#include <memory>
#include <string>
#include <vector>

namespace shapes::GenericShape {

class GenericShape
{
public:
    /*
     * Shape with a name, the base of all shapes.
     */
    explicit GenericShape(const std::string &name);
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
     * Get the area.
     * Each derived shape defines it.
     */
    [[nodiscard]] virtual double getArea() const = 0;

private:
    const std::string name; // kind of shape
};

/*
 * Get the sum of the areas of all shapes.
 */
[[nodiscard]] double getTotalArea(const std::vector<std::unique_ptr<GenericShape>> &allShapes);

} // namespace shapes::GenericShape

#endif // SHAPES_GENERIC_SHAPE_H
