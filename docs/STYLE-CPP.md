# C++ style

How the C++ code of this course is written. It is plain C++17. `python3 tools/check_style.py` checks the rules that are marked **(tool)**
and prints file, line and rule. It finds the usual mistakes, not every one, so the code is read too. `--fix` repairs the layout.

A lecture sometimes has to show what a rule forbids. Then `style-exceptions.txt` names the file or folder, the rule and the reason.

## When a rule starts

The course teaches the rules one after the other, so the programs of the first sections do not follow all of them yet.

| From | Rules |
|---|---|
| section 1 | layout, `int main()`, full names |
| section 2 | `const`, comments |
| section 3 | `std::cerr` for errors, checks first |
| section 4 | `++index`, numbers with a name (`constexpr`) |
| section 5 | `[[nodiscard]]`; declare first, define later, a comment above the declaration |
| section 6 | headers and sources, namespaces, plain `TEST_CASE` |
| section 7 | range-based `for` is allowed, everywhere in this course |
| section 9 | the folders `include`, `src` and `tests` |
| section 11 | `this->`, fixtures with tags for tests |

Lectures about templates, exceptions, `std::move` and the code of others show what the style leaves out. `style-exceptions.txt` names those places.

## 1. Layout

- C-101 **(tool)** A file is exactly what clang-format 18 makes of it with `.clang-format`: four spaces, 100 columns, one argument for each
  line when a call does not fit, `*` and `&` at the name (`const std::string &text`).
- C-102 **(tool)** Lines end with LF, and the last line ends too.
- C-103 One blank line between two parts, never two.

## 2. Files

- C-201 **(tool)** Every project has its own folder with a `CMakeLists.txt`: `examples/NN_name` or `case-studies/name`. The name is in
  lower case with `_` between the words. A project uses no file of another project.
- C-202 **(tool)** Every header `include/Name.h` has its source `src/Name.cpp`.
- C-203 **(tool)** Files in `include/` and `src/` are named after their class: `WordCounter.h`. Test files are `tests/test_WordCounter.cpp`.
  Files with a `main` function are in lower case: `main.cpp`. The only endings are `.h` and `.cpp`.
- C-204 **(tool)** The include guard is `PROJECT_NAME_FILE_NAME_H`: `COUNTER_WORD_LIST_H` for `WordList.h` in `01_counter`. No `#pragma once`.
- C-205 **(tool)** A source file starts with its own header and a blank line.
- C-206 Then come the groups of includes with a blank line between them: standard library, other libraries, own headers. Each group is sorted.
- C-207 **(tool)** Own headers are included with their relative path: `#include "../include/WordList.h"`.
- C-208 **(tool)** Write `#if defined(NAME)`. `#ifdef` is not used, `#ifndef` only for the guard.
- C-209 **(tool)** No comment before the guard or the first include.
- C-210 **(tool)** The code of `WordList.h` and `WordList.cpp` is in `namespace counter::WordList {`: the project, then the file.
- C-211 **(tool)** No `using std::string;` and no `using namespace std;` outside a function. A function may start with
  `using namespace counter;`.
- C-212 **(tool)** A source file outside `tests/` defines no class. A class has a header and a source.
- C-213 **(tool)** A program writes `int main(int argc, char *argv[])`, or `int main()` when it takes no arguments.
- C-214 **(tool)** Code that is only for one system is in `src/posix/` or `src/windows/`. CMake chooses the file.
- C-215 A program first declares its functions, each with a comment, and then defines them in the same order.

```cpp
#ifndef COUNTER_COUNTER_H
#define COUNTER_COUNTER_H

#include <cstddef>

namespace counter::Counter {
```

## 3. Declarations

- C-301 A header declares, the source defines. Only `= default` and `= delete` stand in the header.
- C-302 **(tool)** No templates of our own, no `typedef`, no `constexpr` functions.
- C-303 **(tool)** In a header `[[nodiscard]]` stands before every function that returns a result, never before a `void` function.
  Only the converters of an enum have none: `fromColorType(...)` and `toColorType(...)`.
- C-304 **(tool)** No `const_cast` and no `std::move`.
- C-305 **(tool)** A pointer itself is never `const`: `const char *text`, not `const char *const text`.
- C-306 **(tool)** No pointer parameter for a second result. A function returns it or fills a reference.
- C-307 **(tool)** An empty value is written with its type: `std::string()`, not `{}`. Only `return {};` is allowed.
- C-308 Classes are passed as `const T &`, numbers, enums and `std::string_view` by value. A value parameter is `const` in the definition.
- C-309 Every function and every constructor has a block comment above its declaration. Overloads share the first one.

## 4. Classes

- C-401 **(tool)** Members get their first value in the constructor, not in the class: `int value;`, not `int value = 0;`.
- C-402 **(tool)** Every member has a short comment at the end of its line. For a reference it starts with `// reference`.
- C-403 **(tool)** Only a mutex is `mutable`.
- C-404 **(tool)** `virtual` stands in the base class, `final` in the class that is not derived further. `override` is only for destructors between them.
- C-405 **(tool)** A `std::unique_ptr` is filled with `reset(new Type(...))` and emptied with `reset(nullptr)`.
- C-406 The order is: constructors and destructor, copy and move members, functions, members. Each group has its own `public:` or `private:`.
- C-407 A class that is not a plain value deletes its copy and move members. A class that nobody derives from is `final`.
- C-408 A constructor with parameters is `explicit`.
- C-409 Members and own functions are used with `this->`.

```cpp
private:
    std::size_t limit; // highest value of the counter
    std::size_t value; // current value
```

## 5. Comments

- C-501 **(tool)** A block comment has `/*` and `*/` on their own lines and one complete sentence on each line between them.
- C-502 **(tool)** A `//` comment has one line. It is short, starts in lower case and has no full stop.
- C-503 **(tool)** A `//` comment stands at the start of a block or after a blank line, directly above the code it describes.
- C-504 **(tool)** No `TODO` and no `FIXME`.
- C-505 **(tool)** Warnings of tools are repaired in the code, not switched off with a comment. A single `// NOLINT` is allowed.
- C-506 Every block of a function starts with a comment that says what the block does.
- C-507 The comment of a function starts with a verb: `Get ...`, `Set ...`, `Find ...`, `Send ...`.
- C-508 `// NOTE: ` marks a real trap. It is rare.

```cpp
/*
 * Get the current value of the counter.
 */
[[nodiscard]] std::size_t getValue() const;
```

## 6. Function bodies

- C-601 **(tool)** Decimal numbers have no `U` at the end and no `'` inside, hex digits are upper case: `0xFF`.
- C-602 **(tool)** No cast to `void`. A result that is not needed is `[[maybe_unused]] const int result = call();`.
- C-603 **(tool)** Write `++index`, not `index++` and not `index += 1`.
- C-604 **(tool)** Ask `text.empty()`, not `text.size() == 0`.
- C-605 **(tool)** No C arrays with a fixed size. Use `std::array`, `std::vector` or `std::string`.
- C-606 Checks come first and leave the function early. There is no `else` after them.
- C-607 Every local value that does not change is `const`. One declaration for each line.
- C-608 Only `static_cast`. `reinterpret_cast` is for bytes that are read as characters.
- C-609 A `?:` only chooses a value and is never nested.
- C-610 Every `case` has braces with its `break` or `return` inside.
- C-611 No number without a name, except 0 and 1.

## 7. Loops and algorithms

- C-701 `for (const std::string &name : names)` visits every element, with `const` and `&` unless the loop changes the element. When an algorithm
  says what happens, use it: `std::find_if`, `std::any_of`, `std::sort`. Count with an index only when the index itself is needed.
- C-702 **(tool)** A lambda names what it captures: `[this, &count]`, not `[&]`.
- C-703 **(tool)** Use `std::min`, `std::max` and `std::clamp`, not a comparison of your own.
- C-704 **(tool)** `auto` is for lambdas and for the names of a pair (`const auto &[name, account]`). Every other type is written.
- C-705 **(tool)** A search result is checked with `if` before it is used, not with `?:`.
- C-706 A `for` with an index is right where the index matters.

## 8. Names and types

- C-801 **(tool)** Full words: `message`, `buffer`, `length`, `index`, never `msg`, `buf`, `len`, `idx`.
- C-802 **(tool)** Limits are `MAXIMUM_` and `MINIMUM_`, never `MAX` or `MIN`.
- C-803 **(tool)** No unit in a variable name. Time is a `std::chrono` type. A time constant ends in `_MSEC`.
- C-804 **(tool)** A question to an object is `getOpen()`, not `isOpen()`. `is` is for functions that test their argument.
- C-805 **(tool)** A lookup is `getItemWithName(name)`, not `findItem` or `getItemByName`.
- C-806 **(tool)** No `unsigned`, `long` or `short`. Use `std::size_t` for sizes and `uint8_t` to `int64_t` where the size matters.
- C-807 **(tool)** Two values of one kind are `first` and `second`, `test` and `another`, not `valueA` and `valueB`.
- C-808 Types and files are `PascalCase`, functions and variables `camelCase`, constants `UPPER_SNAKE`.
- C-809 Containers are plural, a number of things ends in `Count`.

## 9. Constants, enums, errors and output

- C-901 **(tool)** A constant in a header is `constexpr`, without `static`.
- C-902 **(tool)** A source file has no constants outside its functions. They stand in the header or in the function that needs them.
- C-903 **(tool)** An enum is `enum class NameType : uint8_t`. Its name ends in `Type`, its first value is `UNKNOWN = 0`.
- C-904 **(tool)** No exceptions. A failure is a `bool`, an empty value or a value of a status enum.
- C-905 **(tool)** Output goes to `std::cout`, errors go to `std::cerr`. No `printf`.
- C-906 **(tool)** Random numbers start from a fixed seed, so that every run is the same.

## 10. Tests

- T-101 **(tool)** Tests use Catch2 and include only `<catch2/catch_all.hpp>`.
- T-102 **(tool)** Every test uses a fixture: `TEST_CASE_METHOD(TestCounter, "Counter starts at zero", "[Counter][testStart]")`.
- T-103 **(tool)** A test name is a sentence with a capital letter and no full stop. The first tag is the class, the second is
  the subject and starts in lower case: `[Counter][testStart]`.
- T-104 **(tool)** Only `REQUIRE` and `REQUIRE_FALSE`. "Is not" is `REQUIRE_FALSE(first == second)`.
- T-105 **(tool)** No `GENERATE`. Many inputs stand in a table, and `std::for_each` walks through it.
- T-106 **(tool)** A size is compared with a value of its type: `items.size() == static_cast<size_t>(3)`.
- T-107 **(tool)** The body of a test uses the members of the fixture without `this->`.
- T-108 **(tool)** A test never sleeps. It waits for a condition with a limit, or it moves its own clock.
- T-109 Every change comes with a test that fails without it.
- T-110 Before CMake is taught, a folder holds `catch_amalgamated.hpp`, `catch_amalgamated.cpp` and `LICENSE.txt` of
  `dep/Catch2`, unchanged, and `catch2/catch_all.hpp` with the one line `#include "../catch_amalgamated.hpp"`. The check
  leaves exactly these files alone, and T-101 holds from the first test on.

## 11. Commits

- G-101 One commit for one file, or for a header with its source. Every commit builds.
- G-102 The first line is `Name: What and why`, for example `Counter: Stop at the limit`. The name is the file without its ending.
