# Condition variables

The main thread sleeps in `wait` until a second thread has a measurement ready and wakes it
with `notify_one`. A `std::mutex` protects the data that both threads use.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/condition_variables

On Windows the program is `build\condition_variables.exe`.

## Output

    temperature: 21.5
