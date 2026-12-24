# Pointers

Employees point to their manager, and the program follows the pointers until it meets
`nullptr`.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/pointer
    cd build && ctest --output-on-failure

On Windows the program is `build\pointer.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    Anna 555-0101
    Clara 555-0100
