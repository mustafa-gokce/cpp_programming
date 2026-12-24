# Lambda functions and algorithms

The program works with a list of invoices and passes lambda functions to algorithms.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/invoices
    cd build && ctest --output-on-failure

On Windows the program is `build\invoices.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    Limit in cents: 10000
    Anna: large invoice
    Invoices above 10000 cents: 2
    Calls of the lambda: 5
