# Classes

A first class: a tank keeps its values private, and only its functions change them. The program
tells the user what the tank refuses. The constructor sets the capacity.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/tank

On Windows the program is `build\tank.exe`.

## Output

    struct: -30
    cannot use 80
    cannot fill 70
    class: 30 of 100
    cannot fill 10
