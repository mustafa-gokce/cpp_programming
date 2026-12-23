# Debugging strategy

The program adds up the points of a game with a bonus. The mistake is found with `gdb` and
repaired, and a test keeps it away.

## Build

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
    cmake --build build

## Run

    ./build/score_hunt
    gdb -q ./build/score_hunt
    cd build && ctest --output-on-failure

On Windows the program is `build\score_hunt.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    Total: 39
