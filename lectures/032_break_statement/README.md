# The break statement

The program repeats each line that you type. The word `quit` leaves the loop with `break`.

## Build

    g++ -std=c++17 -Wall -Wextra -g main.cpp -o main

On Windows add `-static` at the end of the `g++` command.

## Run

    ./main

## Output

    Type lines, quit ends the program
    good morning
    1: good morning
    Ada
    2: Ada
    quit
    Lines: 2
