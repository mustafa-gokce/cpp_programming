# Base and derived classes

A rectangle and a circle share the base class `GenericShape`. The program shows in which order
constructors and destructors run.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/shapes

On Windows the program is `build\shapes.exe`.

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
