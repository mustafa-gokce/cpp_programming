# Command-line arguments: argc and argv

The program takes a path from the command line and prints each argument with its index.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/folder_size .

On Windows the program is `build\folder_size.exe`.

## Output

    0: ./build/folder_size
    1: .
    Path: .
