# Conditional operator, do-while, std::clamp and erase

The program asks for a minimum from 0 to 100 and prints the mean of the values that are not
below it. Then it removes the others and brings the rest into the range.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/measurements
    cd build && ctest --output-on-failure

On Windows the program is `build\measurements.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

With the answers 120 and 10:

    5 values
    Minimum (0 to 100): 120
    Minimum (0 to 100): 10
    mean: 65
    40 55 104 61
    40 55 100 61
    spread: 60
