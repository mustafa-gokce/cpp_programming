# Text files

The program reads the events in the file `events.txt`, prints them and writes a copy of the
file.

## Build

    cmake -S . -B build
    cmake --build build

## Run

Write some lines into `events.txt` with an editor first, beside this file.

    ./build/event_log
    cd build && ctest --output-on-failure

On Windows the program is `build\event_log.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    server started
    user maria logged in
    backup finished
