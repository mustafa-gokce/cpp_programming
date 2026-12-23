# Operator overloading

A date has its own `operator==` and `operator<<`, so two dates are compared and printed like
numbers.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/date
    cd build && ctest --output-on-failure

On Windows the program is `build\date.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    Next meeting: 2027-01-05
