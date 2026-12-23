# Parsing text with std::istringstream

A small command program: it splits each line that you type into words and numbers.

## Build

    g++ -std=c++17 -Wall -Wextra -g -D_GLIBCXX_ASSERTIONS -Werror=return-type main.cpp -o main

On Windows add `-static` at the end of the `g++` command.

## Run

    ./main

## Output

    Commands: add NUMBER NUMBER, say TEXT, quit
    add 3 4
    7
    add 3
    add needs two numbers
    say good morning
    good morning
    quit
