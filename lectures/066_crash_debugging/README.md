# Debugging a crash

The file `main.cpp` is wrong on purpose and ends with an error, so that you can find the
reason. The file `divide.cpp` divides by zero when you type 0.

## Build

    g++ -std=c++17 -Wall -Wextra -g -D_GLIBCXX_ASSERTIONS -Werror=return-type main.cpp -o main
    g++ -std=c++17 -Wall -Wextra -g -D_GLIBCXX_ASSERTIONS -Werror=return-type divide.cpp -o divide

On Windows add `-static` at the end of each `g++` command.

## Run

    ./main
    ./divide

## Output

    $ ./main
    terminate called after throwing an instance of 'std::out_of_range'
      what():  vector::_M_range_check: __n (which is 3) >= this->size() (which is 3)
    Aborted (core dumped)
    $ ./divide
    Players: 4
    Points for each: 25
