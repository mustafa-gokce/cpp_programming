# Object lifetime

Objects print a line when they start and when they end, each one at the end of its block.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/lifetime

On Windows the program is `build\lifetime.exe`.

## Output

    start outer
    start inner
    inside the block
    end inner
    after the block
    end outer
