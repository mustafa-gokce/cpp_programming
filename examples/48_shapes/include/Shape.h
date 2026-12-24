#ifndef SHAPES_SHAPE_H
#define SHAPES_SHAPE_H

#include <memory>
#include <string>
#include <vector>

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
     * Destroy the shape.
     * Virtual, so derived parts end too.
     */
    virtual ~Shape() = default;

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
    std::string name; // kind of shape
};

/*
 * Get the sum of the areas of all shapes.
 */
[[nodiscard]] double getTotalArea(const std::vector<std::unique_ptr<Shape>> &allShapes);

} // namespace shapes

#endif // SHAPES_SHAPE_H
