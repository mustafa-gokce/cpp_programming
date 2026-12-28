# C arrays and C texts

One sum for a C array, a `std::array` and a `std::vector`. A function gets a C array as the
address of its first element and therefore needs the count. The other two know their size.
The program also copies a C text into a `std::string`, which knows its length.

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
    Ada has 3 characters
