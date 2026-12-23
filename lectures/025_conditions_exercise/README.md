# Conditions exercise

A ticket machine: the program reads an age and a day, checks both and prints the price. The
price comes from a function with tests.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/ticket
    cd build && ctest --output-on-failure

On Windows the program is `build\ticket.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    Type your age: 18
    Type the day, 1 (Monday) to 7 (Sunday): 6
    Your ticket costs 12 euros
