# Catch2 for g++

The test library Catch2 with a small header `catch2/catch_all.hpp`. You compile it once, and the
test programs built with `g++` use the object file. Its licence is in `LICENSE.txt`.

## Build

    g++ -std=c++17 -c catch_amalgamated.cpp

It takes several seconds and makes the file `catch_amalgamated.o`. The folder has no program to run.
