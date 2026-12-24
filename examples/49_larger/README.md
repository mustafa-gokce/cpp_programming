# Function templates

One function template, `getLarger`, returns the larger of two values. The program calls it with `int`, `double` and `std::string`, and the
compiler creates one function for each of these types.

```
cmake -S . -B build
cmake --build build
./build/larger
cd build && ctest --output-on-failure
```
