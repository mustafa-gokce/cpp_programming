# std::map

The program finds a number by its name in a `std::map` and prints all names in two ways.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/phone_book
    cd build && ctest --output-on-failure

On Windows the program is `build\phone_book.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    Full type:
    Anna: 555-0101
    Ben: 555-0142
    Carl: 555-0177
    With auto:
    Anna: 555-0101
    Ben: 555-0142
    Carl: 555-0177
