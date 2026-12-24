# Text files

The program adds three events to the end of the file `events.txt`. It prints nothing itself, so
the second command shows the file.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/event_log
    cat events.txt

On Windows the program is `build\event_log.exe`.

## Output

    $ ./build/event_log
    $ cat events.txt
    server started
    user maria logged in
    backup finished
