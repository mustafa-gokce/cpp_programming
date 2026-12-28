# One of several types

A setting keeps a `bool`, an `int` or a `std::string` in one `std::variant`. `std::visit`
calls the `getText` that fits the value inside, and `std::get_if` asks for one type.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/variants
    cd build && ctest --output-on-failure

On Windows the program is `build\variants.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    sound: on
    volume: 70
    room: 'kitchen'
    number: volume = 70
