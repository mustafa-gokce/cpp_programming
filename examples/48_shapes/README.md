# Base classes and virtual functions

A rectangle and a circle share the base class `Shape`. One function prints the area of both through a reference to `Shape`, and the virtual
function `getArea` of the object runs.

`Shape` is abstract: `getArea` is pure virtual, so each object is a rectangle or a circle.

The program keeps both in one `std::vector<std::unique_ptr<Shape>>`, prints each area and the total area.

```
cmake -S . -B build
cmake --build build
./build/shapes
cd build && ctest --output-on-failure
```
