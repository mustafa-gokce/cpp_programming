# Function templates

One function template, `getLarger`, returns the larger of two values. The compiler creates
one function for each type that the program uses: `int`, `double` and `std::string`.
A type needs the operator `<` and has to be copyable.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/larger
    cd build && ctest --output-on-failure

On Windows the program is `build\larger.exe`. In PowerShell type `cd build` and
`ctest --output-on-failure` on two lines.

## Output

    7
    4.5
    pear
