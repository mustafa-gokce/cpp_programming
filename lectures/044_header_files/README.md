# Header and source files

A function that squares a number is declared in a header, defined in a source file and called
from `main.cpp`.

## Build

    g++ -std=c++17 -Wall -Wextra -g -Werror=return-type main.cpp Square.cpp -o main

On Windows add `-static` at the end of the `g++` command.

## Run

    ./main

## Output

    5 squared is 25
