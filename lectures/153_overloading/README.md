# Function overloading

Four functions have the name `getText`, one each for `bool`, `int`, `double` and
`std::string`. The type of the argument selects the function. A default argument gives a
decimal number two digits.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/overloading
    cd build && ctest --output-on-failure

On Windows the program is `build\overloading.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    room: 'kitchen'
    persons: 4
    window open: yes
    temperature: 21.50
    power: 1.238
