# Base classes and virtual functions

The program keeps two shapes in a `std::vector` of their base class and adds up their areas.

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
    end Rectangle
    end Circle
