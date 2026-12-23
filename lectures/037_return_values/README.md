# Return values

The program prints temperatures in Celsius and Fahrenheit. A function returns the converted value.

## Build

    g++ -std=c++17 -Wall -Wextra -g -Werror=return-type main.cpp -o main

On Windows add `-static` at the end of the `g++` command.

## Run

    ./main

## Output

    0 C = 32 F
    20 C = 68 F
    40 C = 104 F
    60 C = 140 F
    80 C = 176 F
    100 C = 212 F
    Body and room differ by 30.6 F
