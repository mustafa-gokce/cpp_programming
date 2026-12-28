# Temporary files

Each object creates a file with one line of text and removes it when the object ends.
A copy gets a file of its own, and a copy assignment replaces only the text.
A move hands the file over, and the other object has no file any more.
The move functions are `noexcept`, so a growing `std::vector` moves its files and copies none.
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

    copy: [temporary_2.txt] changed copy
    draft: [temporary_1.txt] first draft
    archive: [temporary_1.txt] first draft
    draft: []
    files created: 5
