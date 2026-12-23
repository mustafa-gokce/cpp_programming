# To-do list

A to-do list: you add tasks, mark them as done and show them. Its functions have tests.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/todo
    cd build && ctest --output-on-failure

On Windows the program is `build\todo.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    Commands: add TEXT, done NUMBER, show, quit
    add buy milk
    done 1
    show
    1. buy milk (done)
    done 9
    There is no task 9
    quit
