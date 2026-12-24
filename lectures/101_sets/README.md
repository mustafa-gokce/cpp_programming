# std::set

The program keeps the names of users in a `std::set`, so each name is there only once.

## Build

    cmake -S . -B build
    cmake --build build

## Run

    ./build/logins

On Windows the program is `build\logins.exe`.

## Output

    Users today: 3
    anna
    ben
    maria
    ben: 1
    ben after erase: 0
