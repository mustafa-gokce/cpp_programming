# Enumerations

An `enum class` names the status of an order, and a function with a `switch` uses it. The
folder has no program of its own, only the tests.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/order_status_test -r compact --rng-seed 1

On Windows the program is `build\order_status_test.exe`.

## Output

    RNG seed: 1
    All tests passed (3 assertions in 3 test cases)
