# Shared counter

Two threads add one to the same counter, a million times each. A `std::mutex` protects the
value, and a `std::lock_guard` locks and unlocks it, so no step is lost.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/shared_counter
    cd build && ctest --output-on-failure

On Windows the program is `build\shared_counter.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    counter: 2000000
