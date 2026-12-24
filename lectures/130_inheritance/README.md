# Base classes and virtual functions

A rectangle and a circle share the base class `GenericShape`. One function prints the area of
both through a reference to it, because `getArea` is virtual.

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
    end Circle
    end Shape
    end Rectangle
    end Shape
