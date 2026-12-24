# Inventory

A command-line tool that keeps the items of a workshop in a text file: it adds and takes pieces
and lists what is below its minimum.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/inventory stock.txt low
    cd build && ctest --output-on-failure

On Windows the program is `build\inventory.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    screws: 40 of 50
    wood glue: 2 of 4
