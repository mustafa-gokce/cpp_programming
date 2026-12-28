# Word statistics

A program in the style of another author, made to be read: it counts the words of a text
file. Tests keep its behaviour while the program gets a minimum length for words.

## Build

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
    cmake --build build

## Run

    ./build/word_stats text.txt
    cd build && ctest --output-on-failure

On Windows the program is `build\word_stats.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    10 words, 7 different
    sensor: 2
    highest count: 3
