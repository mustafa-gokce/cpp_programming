# Lambda functions and algorithms

The program works with a list of invoices and passes a lambda function to an algorithm. The
lambda captures the limit that you type.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/invoices

On Windows the program is `build\invoices.exe`.

## Output

    Limit in cents: 10000
    Anna: large invoice
    Invoices above 10000 cents: 2
    Calls of the lambda: 5
