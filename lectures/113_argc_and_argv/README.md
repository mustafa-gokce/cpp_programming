# Files and folders: std::filesystem

The program takes a path from the command line and prints the size of each file in this folder.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/folder_size data

On Windows the program is `build\folder_size.exe`.

## Output

    prices.txt: 32 bytes
    tasks.txt: 26 bytes
    temperatures.txt: 15 bytes
    Total: 73 bytes
