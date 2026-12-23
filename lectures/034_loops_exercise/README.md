# Loops exercise

A number guessing game with a limited number of tries and a hint after each wrong guess.

## Build

    g++ -std=c++17 -Wall -Wextra -g main.cpp -o main

On Windows add `-static` at the end of the `g++` command.

## Run

    ./main

## Output

    Guess my number from 1 to 100
    Tries: 5
    Try 1: 10
    My number is larger
    Try 2: 50
    My number is smaller
    Try 3: 42
    You found it!
