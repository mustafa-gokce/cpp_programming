# std::vector

The program keeps the points of a player in a `std::vector`, prints each value with its index
and adds them up.

## Build

    g++ -std=c++17 -Wall -Wextra -g -Werror=return-type main.cpp -o main

On Windows add `-static` at the end of the `g++` command.

## Run

    ./main

## Output

    Rounds: 3
    round 1: 7
    round 2: 4
    round 3: 9
    Total: 20
