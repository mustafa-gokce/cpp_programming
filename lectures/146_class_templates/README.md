# Class templates

One class template, `History`, keeps a value and its old values, so that a change can be
undone. The program uses it with `std::string` and with `int`.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/history
    cd build && ctest --output-on-failure

On Windows the program is `build\history.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    Report: 5
    quantity 2
    quantity 1
    title Draft
