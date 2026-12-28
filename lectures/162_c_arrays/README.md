# C arrays

One sum for a C array, a `std::array` and a `std::vector`. A function gets a C array as the
address of its first element and therefore needs the count. The other two know their size.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/arrays
    cd build && ctest --output-on-failure

On Windows the program is `build\arrays.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    C array: 28
    std::array: 28
    std::vector: 28
