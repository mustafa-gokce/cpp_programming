# Task queue

Lambdas are stored as `std::function<void()>` in a `std::queue`. The program runs them
later, in the order in which they came in.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/task_queue

On Windows the program is `build\task_queue.exe`.

## Output

    clean the cache
    save report.txt
    2 tasks before me
