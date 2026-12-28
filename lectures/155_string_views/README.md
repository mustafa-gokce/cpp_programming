# Text views

A `std::string_view` shows a part of a text without copying its characters. Three functions
take the name and the value out of a line such as `room = kitchen`.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/string_views
    cd build && ctest --output-on-failure

On Windows the program is `build\string_views.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    70
    room is kitchen
    first room: kitchen
