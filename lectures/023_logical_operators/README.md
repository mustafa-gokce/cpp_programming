# Logical operators

The program reads a day and an hour and says whether a shop is open, with `&&`, `||` and `!`.

## Build

    g++ -std=c++17 -Wall -Wextra main.cpp -o main

On Windows add `-static` at the end of the `g++` command.

## Run

    ./main

## Output

    Type the day, 1 (Monday) to 7 (Sunday): 3
    Type the hour, 0 to 23: 10
    The shop is open
