# Text files

The program reads the events in the file `events.txt` and prints each line with its number.

## Build

    cmake -S . -B build
    cmake --build build

## Run

Write some lines into `events.txt` with an editor first, beside this file.

    ./build/event_log

On Windows the program is `build\event_log.exe`.

## Output

    1: server started
    2: user maria logged in
    3: backup finished
