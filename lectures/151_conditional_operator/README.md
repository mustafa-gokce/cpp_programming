# Conditional operator, continue and do-while

The program counts five values of the humidity and asks for a minimum until the answer is
from 0 to 100. Then it prints the mean of the values that are not below the minimum.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/measurements
    cd build && ctest --output-on-failure

On Windows the program is `build\measurements.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

With the answers -5, 120 and 10:

    5 values
    Minimum (0 to 100): -5
    Minimum (0 to 100): 120
    Minimum (0 to 100): 10
    mean: 65
