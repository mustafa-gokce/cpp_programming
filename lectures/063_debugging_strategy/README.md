# Debugging strategy

The program adds up the points of a game with a bonus, and its total is wrong on purpose: 39 is
right. It is used to practise the search for a mistake with `gdb`.

## Build

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
    cmake --build build

## Run

    ./build/score_hunt
    gdb -q ./build/score_hunt

On Windows the program is `build\score_hunt.exe`.

## Output

    Total: 34
