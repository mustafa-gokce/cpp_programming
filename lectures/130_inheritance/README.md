# Base classes and virtual functions

The program keeps two shapes in a `std::vector` of their base class, adds up their areas and
asks with `dynamic_cast` which one has a radius.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/shapes
    cd build && ctest --output-on-failure

On Windows the program is `build\shapes.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    start Shape
    start Rectangle
    start Shape
    start Circle
    rectangle: 12
    circle: 12.5664
    total area: 24.5664
    largest radius: 2
    end Rectangle
    end Circle
