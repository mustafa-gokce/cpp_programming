# Examples

- One folder for each example, named `NN_what_it_shows`, for example `01_first_target`.
- Every folder with a number is a complete CMake project. It uses nothing from another example, only `dep/`.
- The folder `catch` is no example. It holds Catch2 for the tests that are built with one `g++` command.
- One small file is enough: `CMakeLists.txt` and `main.cpp`. More code goes to `include/`, `src/` and `tests/`.
