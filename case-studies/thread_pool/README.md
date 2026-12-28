# Duplicate finder

The program finds files with equal content in one folder: it groups them by the hash value of
their content. The six small files in `data` are there to try it. The program
`thread_pool_demo` shows the thread pool alone.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/thread_pool data
    cd build && ctest --output-on-failure

On Windows the program is `build\thread_pool.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    same hash value: prices.txt prices_old.txt
    same hash value: tasks.txt tasks_copy.txt
    6 files checked
