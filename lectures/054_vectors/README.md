# std::vector

The program keeps the points of a player in a `std::vector`, reads single values and adds and
removes one at the end.

## Build

    g++ -std=c++17 -Wall -Wextra -g -Werror=return-type main.cpp -o main

On Windows add `-static` at the end of the `g++` command.

## Run

    ./main

## Output

    Rounds: 3
    First: 7
    Last: 9
    Index 0: 7
    Index 1: 4
    Rounds: 4, last: 6
    Rounds: 3, last: 9
