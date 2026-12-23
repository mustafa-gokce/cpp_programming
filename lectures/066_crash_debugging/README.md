# Debugging a crash

The file `main.cpp` is wrong on purpose and ends with an error, so that you can find the
reason.

## Build

    g++ -std=c++17 -Wall -Wextra -g -D_GLIBCXX_ASSERTIONS -Werror=return-type main.cpp -o main

On Windows add `-static` at the end of the `g++` command.

## Run

    ./main

## Output

    terminate called after throwing an instance of 'std::out_of_range'
      what():  vector::_M_range_check: __n (which is 3) >= this->size() (which is 3)
    Aborted (core dumped)
