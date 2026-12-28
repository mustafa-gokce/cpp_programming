# Duplicate finder

The program finds files with equal content in one folder: it groups them by the hash value of
their content. The threads of a pool read the files, the second argument says how many, from 1
to 64. The program `thread_pool_demo` shows the thread pool alone.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/thread_pool data 4
    cd build && ctest --output-on-failure

On Windows the program is `build\thread_pool.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    same hash value: prices.txt prices_old.txt
    same hash value: tasks.txt tasks_copy.txt
    6 files checked
