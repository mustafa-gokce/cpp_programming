# Exceptions

The program reads a number from the command line with `std::stoi`. When the word is no
number, `std::stoi` throws an exception. The program catches it and prints `what()`.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/percent 75
    ./build/percent abc

On Windows the program is `build\percent.exe`.

## Output

    $ ./build/percent 75
    Percentage: 75
    $ ./build/percent abc
    Not possible: stoi
