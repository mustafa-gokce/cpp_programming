# Sum, count and maximum

The program reads the steps of seven days and finds the sum, the best day and the number of days
that reach a goal.

## Build

    g++ -std=c++17 -Wall -Wextra main.cpp -o main

On Windows add `-static` at the end of the `g++` command.

## Run

    ./main

## Output

    Steps on day 1: 8000
    Steps on day 2: 12000
    Steps on day 3: 4500
    Steps on day 4: 10000
    Steps on day 5: 7600
    Steps on day 6: 15000
    Steps on day 7: 3000
    Sum: 60100 steps
    Best day: day 6 with 15000 steps
    Days with at least 10000 steps: 3
