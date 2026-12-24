# Object lifetime

Objects print a line when they start and when they end, also when a `std::unique_ptr` owns them
and hands them over.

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
    start owned
    the owner lives
    the old owner is empty
    start second
    end owned
    end second
    the owner is gone
    end outer
