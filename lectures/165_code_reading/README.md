# Word statistics

A program in the style of another author, made to be read: it counts the words of a text
file.

## Build

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
    cmake --build build

## Run

    ./build/word_stats text.txt

On Windows the program is `build\word_stats.exe`.

## Output

    10 words, 7 different
    sensor: 2
    highest count: 3
