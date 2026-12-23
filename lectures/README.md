# Lectures

- One folder for each example, named after its subject with the number of the lecture in which it begins: `123_pointers` begins in lecture 123.
- Every folder but one is a complete CMake project with a `README.md`. It uses nothing from another example, only `dep/` and `tools/`.
- The folder `049_catch` is no example. It holds Catch2 for the tests that are built with one `g++` command.
- A small example has only `CMakeLists.txt` and `main.cpp`. More code goes to `include/`, `src/` and `tests/`, in the examples before lecture 71 it lies beside `main.cpp`.
