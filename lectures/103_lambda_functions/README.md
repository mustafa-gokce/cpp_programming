# Lambda functions and algorithms

The program works with a list of invoices and passes a lambda function to an algorithm.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/invoices

On Windows the program is `build\invoices.exe`.

## Output

    Anna: large invoice
    Invoices above 100.00: 2
