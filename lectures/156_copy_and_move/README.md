# Temporary files

Each object creates a file with one line of text and removes it when the object ends.
A static member counts the files that all objects together have created.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/copy_and_move
    cd build && ctest --output-on-failure

On Windows the program is `build\copy_and_move.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    temporary_1.txt
    temporary_2.txt
    files created: 2
