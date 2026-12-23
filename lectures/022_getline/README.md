# Reading a line with std::getline

The program reads a number and then a whole line, and checks both inputs.

## Build

    g++ -std=c++17 -Wall -Wextra main.cpp -o main

On Windows add `-static` at the end of the `g++` command.

## Run

    ./main

## Output

    Type your age: 36
    Type your full name: Ada Lovelace
    Ada Lovelace is 36
