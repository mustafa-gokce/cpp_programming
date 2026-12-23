# Off-by-one errors

The file `wrong.cpp` has a loop that is wrong on purpose, for the debugger. The file `main.cpp`
adds up the numbers from 1 to 5 correctly.

## Build

    g++ -std=c++17 -Wall -Wextra -g wrong.cpp -o wrong
    g++ -std=c++17 -Wall -Wextra -g main.cpp -o main

On Windows add `-static` at the end of each `g++` command.

## Run

    ./wrong
    ./main

## Output

    $ ./wrong
    Sum from 1 to 5: 10
    $ ./main
    Sum from 1 to 5: 15
