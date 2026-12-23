# Reading numbers with std::cin

The program reads a whole number that you type, checks that it could be read and prints twice the
number.

## Build

    g++ -std=c++17 -Wall -Wextra main.cpp -o main

On Windows add `-static` at the end of the `g++` command.

## Run

    ./main

## Output

    Type a whole number: 21
    Twice: 42
