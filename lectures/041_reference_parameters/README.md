# Reference parameters

A function adds points to a score of its caller through a reference parameter.

## Build

    g++ -std=c++17 -Wall -Wextra -g -Werror=return-type main.cpp -o main

On Windows add `-static` at the end of the `g++` command.

## Run

    ./main

## Output

    Inside addPoints: 10
    Score: 10
