# Two threads

A program starts a second thread with a lambda and waits for it with `join`. The main thread
and the second thread print at the same time, so the order of their lines can change.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/two_threads

On Windows the program is `build\two_threads.exe`.

## Output

One of the possible orders:

    report: page 1
    report: page 2
    report: page 3
    backup: file 1
    backup: file 2
    backup: file 3
    both threads are done
