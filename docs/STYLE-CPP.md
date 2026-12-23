# C++ style

How the C++ code of this course is written. It is plain C++17. `python3 tools/check_style.py` checks the rules that are marked **(tool)**
and prints file, line and rule. It finds the usual mistakes, not every one, so the code is read too. `--fix` repairs the layout.
It needs clang-format 18, clang-tidy 18 and a compiler, `--no-const` leaves out the search for missing `const`.

A lecture sometimes has to show what a rule forbids. Then `style-exceptions.txt` names the file or folder, the rule and the reason. Several rules
with one reason stand on one line with commas between them.

## When a rule starts

The course teaches the rules one after the other, so the programs of the first sections do not follow all of them yet.

| From | Rules |
|---|---|
| section 1 | layout, `int main()`, full names |
| section 2 | `const` for every value that stays (lecture 13); a comment at every block, names in `camelCase` (lecture 15); the comment of an `if` above it, or above its `else if` |
| section 3 | `std::cerr` for errors, checks first, a `bool` is an adjective (lecture 17) |
| section 4 | `++index` (lecture 26); numbers with a name, `static constexpr int dayCount = 7;` (lecture 28) |
| section 5 | the result of a function in a last block of its own (lecture 37); `[[nodiscard]]` (lecture 38); declare first, define later, a comment above the declaration, `const` at a value parameter only in the definition (lecture 40); texts and lists as `const` references (lecture 42); functions of at most 40 lines (lecture 43) |
| section 6 | a comment with the unit behind every constant of a header (lecture 46); headers and sources, namespaces, plain `TEST_CASE`, tests for every project (lecture 50) |
| section 7 | range-based `for`, until lecture 105; code that is written after it uses the algorithms (C-701); `return {};` (lecture 60) |
| section 8 | `.at()` in tests (lecture 66) |
| section 9 | the folders `include`, `src` and `tests` |
| section 10 | a first value for every number of a struct, `const` members of a struct (lecture 77); a number for every value of an enum (lecture 80) |
| section 11 | `this->` and `private:` (lecture 82); the comment of a class at its first constructor, brackets for its arguments, `explicit` (lecture 83); `const` members and `const` member functions (lecture 84); fixtures with tags for tests (lecture 86) |
| section 12 | `Settings.h` for the limits of a project; `UNKNOWN` on `default` in a `switch` (lecture 96) |
| section 13 | `cbegin()` and `cend()` (lecture 102); algorithms instead of loops over the elements (lecture 106) |
| section 14 | the result of writing is checked, an own data file is replaced as a whole (lecture 108); `tests/test_main.cpp` in a case study (lecture 115) |
| section 16 | copy and move members that are deleted (lecture 129) |
| section 17 | a base is `Generic...`, members of a fixture are `protected` (lecture 130); `virtual` and `override` (lecture 131); `final` (lecture 132) |
| section 20 | overloads share the first comment (lecture 153); `std::string_view` for a parameter and for fixed texts (lecture 155) |
| section 22 | the lock is the first member and is held for a short block (lecture 169) |

Lectures about templates, exceptions, `std::move`, static members, copy and move operations, `std::variant` and the code of others show what the
style leaves out. `style-exceptions.txt` names those places.

## 1. Layout

- C-101 **(tool)** A file is exactly what clang-format 18 makes of it with `.clang-format`: four spaces, 100 columns, one argument for each
  line when a call does not fit, `*` and `&` at the name (`const std::string &text`).
- C-102 **(tool)** Lines end with LF, and the last line ends too.
- C-103 One blank line between two parts, never two.

## 2. Files

- C-201 **(tool)** Every project has its own folder with a `CMakeLists.txt`: `lectures/NNN_subject` or `case-studies/name`. NNN is the number of the
  lecture in which the folder begins, the subject has one to three words in lower case with `_` between them. A project uses no file of
  another project.
- C-202 **(tool)** Every header `include/Name.h` has its source `src/Name.cpp`, only `Settings.h` has none. A subfolder exists on both sides, and no
  header stands below `src/`.
- C-203 **(tool)** Files in `include/` and `src/` are named after their class: `WordCounter.h`, their folders are in lower case. Test files are
  `tests/test_WordCounter.cpp`. Files with a `main` function are in lower case: `main.cpp`. The only endings are `.h` and `.cpp`.
- C-204 **(tool)** The include guard is `PROJECT_NAME_FILE_NAME_H`: `COUNTER_WORD_LIST_H` for `WordList.h` of the project `counter`. The name of the
  project stands in its `CMakeLists.txt`. No `#pragma once`.
- C-205 **(tool)** A source file starts with its own header and a blank line, also where it lies flat beside `main.cpp`.
- C-206 **(tool)** Then come the groups of includes with a blank line between them: standard library, other libraries, own headers. Each group is sorted.
- C-207 **(tool)** Own headers are included with their relative path: `#include "../include/WordList.h"`, from another header in `include/` too.
- C-208 **(tool)** Write `#if defined(NAME)`. `#ifdef` is not used, `#ifndef` only for the guard.
- C-209 **(tool)** No comment before the guard or the first include.
- C-210 **(tool)** The code of `WordList.h` and `WordList.cpp` is in `namespace counter::WordList {`: the project, then the file. A class is then
  `counter::WordList::WordList`.
- C-211 **(tool)** No `using std::string;`, and `using namespace std;` is never written. `using namespace counter;`, the project's own, stands only in a test
  file, once after the includes. `using namespace std::chrono_literals;` is allowed.
- C-212 **(tool)** A source file outside `tests/` defines no class. A class has a header and a source.
- C-213 **(tool)** A program writes `int main(int argc, char *argv[])`, or `int main()` when it takes no arguments.
- C-214 **(tool)** Code that is only for one system is in `src/posix/` or `src/windows/`. CMake chooses the file.
- C-215 A program first declares its functions, each with a comment, and then defines them in the same order. A function that only one source of
  a library uses is `static` and stands at the top of this source with its comment.
- C-216 **(tool)** Every folder has a small `README.md` with ten to twenty lines, the empty ones not counted: a title, one short paragraph that begins
  with a word and says what the program shows, then only `## Build`, `## Run` with the line for the tests, and `## Output` with what a real run
  prints. A session that is typed is a short one. An output of ten lines or more stands whole all the same, then the file has at most thirty lines.
  The commands work and print the same at every tag, so a program that grows has a new text for each output. `## Run` always starts a program; a
  folder with tests only starts the test program. Several programs stand below `## Output` again, each with `$` above what it prints. The line for
  Windows is always the same: ``In PowerShell type `cd build` and `ctest --output-on-failure` on two lines.``
- C-217 **(tool)** A source defines its functions in the order of the header. A header has constants, enums each with its converters, functions, structs,
  classes, the base before the derived class; a function that takes a type of the header stands below this type. A source starts with what only it
  needs: enums, constants, helpers.

```cpp
#ifndef COUNTER_COUNTER_H
#define COUNTER_COUNTER_H

#include <cstddef>

namespace counter::Counter {
```

## 3. Declarations

- C-301 **(tool)** A header declares, the source defines, a getter and an empty destructor too. Only `= default` of other functions and `= delete` stand in
  the header, and a template stands in it completely.
  Right: `[[nodiscard]] int getCount() const;` Wrong: `int getCount() const { return this->count; }`
- C-302 **(tool)** No templates of our own, no `typedef`, no `constexpr` functions.
- C-303 **(tool)** `[[nodiscard]]` stands before the declaration of a function that only answers: a `const` member and a free function such as `getTotal`. An action
  has it when a lost result is a mistake: `[[nodiscard]] bool withdraw(int64_t cents);`. A `void` function, `main` and the converters of an enum
  never have it.
- C-304 **(tool)** No `const_cast` and no `std::move`.
- C-305 **(tool)** A pointer itself is never `const`: `const char *text`, not `const char *const text`.
- C-306 **(tool)** No pointer parameter for a second result. A function returns it or fills a reference: `bool readLevel(int &level);`
- C-307 **(tool)** An empty result is `return {};`, an empty argument has its type: `send(std::string())`. `return std::nullopt;` says what it is and stays. A
  variable has no `{}`, only a `std::array` has: `std::array<int, 7> week{};`
- C-308 **(tool)** Classes are passed as `const T &`, numbers, `bool`, enums and `std::string_view` by value. A value parameter is `const` in the
  definition and plain in the declaration: `void fill(int added);` in the header, `void Tank::fill(const int added)` in the source. Every
  parameter has a name, one that a function does not use is marked: `[[maybe_unused]] const std::string &name`. An owner that is given away is a
  `std::unique_ptr` by value, without `const`.
- C-309 **(tool)** Every function and every constructor has a block comment above its declaration. Overloads and further constructors share the first one. A
  destructor, an access line, an include and an alias need none; a destructor that does something may say it.

## 4. Classes

- C-401 **(tool)** Members get their first value in the constructor, not in the class: `int value;`, not `int value = 0;`. The initializer list has one member
  on each line, in the order of the declaration, with brackets: `: litres(litres)`. Braces are only for a struct, an array or a list of values.
- C-402 **(tool)** Every member has a short comment at the end of its line that says what it is, also without its name: `// name of the owner`, not
  `// name`, not `// of the owner` and not `// new for each test`. For a reference it starts with `// reference`. Members of one subject have no blank
  line between them.
- C-403 **(tool)** Only a mutex is `mutable`.
- C-404 **(tool)** `virtual` stands in the base class, `final` behind the function of the last class, `override` where others still derive, for a destructor too.
  `virtual` never stands together with one of them.
  Right: `virtual void draw() const = 0;` and in the last class `void draw() const final;` Wrong: `virtual void draw() const override;`
- C-405 **(tool)** A `std::unique_ptr` is filled with `reset(new Type(...))` and emptied with `reset(nullptr)`.
- C-406 **(tool)** The first `public:` holds only how an object comes and goes: constructors, destructor, functions that create an object, the deleted members.
  Then come the functions and last the data, each kind under its own `public:`, `protected:` or `private:`. A setter stands directly below its getter.
  The members have the order lock, what the constructor gets, what it creates, state.
- C-407 **(tool)** A class that nobody derives from is `final`. A base that holds common state is called `Generic...`: `class GenericPump`,
  `class GardenPump final : public GenericPump::GenericPump`. A class that is not a plain value deletes copy and move, always with these lines. A
  destructor with nothing to do is `= default` in the source.
- C-408 **(tool)** A constructor with parameters is `explicit`.
- C-409 **(tool)** Members and own functions are used with `this->`, static ones and constants with the name of the class: `Tank::getLimit()`. The functions of
  a fixture do the same, only the body of a test has none.
- C-410 **(tool)** In a struct every number, `bool` and enum has a first value: `int seconds = 0;`.
- C-411 **(tool)** A member of a class or struct that nothing changes after the constructor is `const`. When its value is calculated, a small function does it in the
  initializer list: `: capacity(getValidCapacity(capacity))`. Pointers have no `const`, and neither has a class whose objects are assigned or
  sorted, because a `const` member cannot be assigned.
- C-412 **(tool)** A member function that changes no member is `const`.
- C-413 **(tool)** A struct and an enum have a block comment above them. The comment of a class stands above its first constructor and says
  what an object is, not that it is made. A class without a constructor has it above the class. A fixture begins with `Water tank test fixture.`
  Right: `Water tank with a fixed capacity.` Wrong: `Construct a tank.`
- C-414 **(tool)** A struct is only data, it has no functions. A type stands before the class that uses it, not inside. An object that lives as long as its
  owner is a plain member, a `std::unique_ptr` is for one that is created again or that is a list of bases.

```cpp
class Counter final
{
public:
    /*
     * Counter that stops at its limit.
     */
    explicit Counter(std::size_t limit);
    ~Counter();

    // delete copy constructor and copy assignment operator
    Counter(const Counter &) = delete;
    Counter &operator=(const Counter &) = delete;

    // delete move constructor and move assignment operator
    Counter(Counter &&) = delete;
    Counter &operator=(Counter &&) = delete;

public:
    /*
     * Get the current value.
     */
    [[nodiscard]] std::size_t getValue() const;

private:
    const std::size_t limit; // highest value of the counter
    std::size_t value;       // current value
};
```

## 5. Comments

- C-501 **(tool)** A block comment has `/*` and `*/` on their own lines and one complete sentence on each line between them.
- C-502 **(tool)** A `//` comment has one line. It is short, starts in lower case and has no full stop.
- C-503 **(tool)** A `//` comment stands at the start of a block or after a blank line, directly above the code it describes.
- C-504 **(tool)** No `TODO` and no `FIXME`.
- C-505 **(tool)** Warnings of tools are repaired in the code, not switched off with a comment. A bare `// NOLINT` stands only behind a macro that a library asks
  for. Code that is not needed is removed, not turned into a comment.
- C-506 **(tool)** Every block of a function starts with a comment that says what the block does, in a test too. A getter says what it gives:
  `// expose the level`. Another function of one statement needs none, and neither does a test of one block or the converter of an enum,
  `fromColorType` and `toColorType`.
- C-507 **(tool)** The comment of a function starts with a verb: `Get ...`, `Get whether ...`, `Set ...`, `Find ...`, `Send ...`. For `getX` and `isX`
  it is always `Get`.
- C-508 `// NOTE: ` marks a real trap. It is rare.
- C-509 A comment says what the code cannot say: the reason, the unit, the limit. It does not repeat the code, and it never tells what the code was before.
- C-510 **(tool)** The result of a function stands in a last block of its own: a blank line, a comment, the `return`. Only `const` and `constexpr` declarations may
  stand in this block, a statement that does or changes something may not. `return 0;` at the end of `main` is no result.
  Wrong: `this->level += litres;` and `return true;` in one block
- C-511 **(tool)** Behind the code stand comments only for members, constants, values of an enum and rows of a table, never behind a statement.
- C-512 **(tool)** The comment of an `if` stands above it. A branch with a comment of its own starts on a new line below this comment.
- C-513 **(tool)** The words are always the same, a reason may follow after a comma. A check says what must be true: `// name must not be empty`, or what is
  looked at: `// check the name`. The tool reads the comment of each check that ends a function with `false` or without a value. Steps are
  `// create the list`, `// iterate over the orders`, `// expose the result`, `// notify the user`, `// warn the user`, `// do not proceed further`.
  Wrong: `// check if the name is empty`, and `// a negative amount would add money` above a check
- C-514 **(tool)** A header has `//` lines only for the deleted members, for `// forward declaration ...` and for `// check settings`. Everything else has a block
  comment, an alias too. Wrong: `// getters`
- C-515 cppcheck prints nothing but the places of `tools/cppcheck.txt`, each with its reason: `python3 tools/run_cppcheck.py`. The code is changed,
  not the list. The Actions of the repository run it for every change.

```cpp
/*
 * Get the current value of the counter.
 */
[[nodiscard]] std::size_t getValue() const;
```

## 6. Function bodies

- C-601 **(tool)** Decimal numbers have no `U` at the end and no `'` inside, hex digits are upper case: `0xFF`.
- C-602 **(tool)** No cast to `void`. A result that is not needed is `[[maybe_unused]] const int result = call();`.
- C-603 **(tool)** Write `++index`, not `index++` and not `index += 1`, in the head of a `for` too.
- C-604 **(tool)** Ask `text.empty()`, not `text.size() == 0`. A `bool` stands bare, a pointer is compared: `if (open && tank != nullptr)`, not `open == true && tank`.
- C-605 **(tool)** No C arrays. Use `std::array`, `std::vector` or `std::string`.
- C-606 **(tool)** Checks come first and leave the function early. There is no `else` after them.
- C-607 **(tool)** Every local value that does not change is `const`. One declaration for each line, `=` for a value, brackets for a constructor, braces only for a
  struct, an array or a list of values. Right: `int sum = 0;` and `Tank tank(20);` Wrong: `int sum, count;`, `int sum{0};` and `Tank tank{20};`
- C-608 **(tool)** Only `static_cast<double>(level)`, not `double(level)`. `dynamic_cast` only when one derived class has what is asked for, `reinterpret_cast`
  only for bytes that are read as characters.
- C-609 A `?:` only chooses a value and is never nested.
- C-610 **(tool)** Every `case` has braces with its `break` or `return` inside. The `UNKNOWN` case stands on `default: {` at the end, so every value
  has an answer, and the tests ask for each one (C-912). Only `lectures/080_enumerations` leaves `default` out, because lecture 81 shows how the
  compiler names a forgotten value.
- C-611 **(tool)** No number without a name, except 0, 1 and a 2 that means a half or a pair. A mark of a format, such as the `;` between the parts of
  a line, may stand bare inside the one function that reads it. When a second function knows it, it is a constant: `SEPARATOR` in `Settings.h`, or
  `static constexpr char Separator = '=';` at the top of the only source that needs it. The tool finds the marks.
- C-612 **(tool)** A value and its check are one block, when the value has no other use before: `// order must be found`, the search, then directly `if (iterator == ...)`.
- C-613 **(tool)** A function has at most 40 lines between its braces. `main` reads the arguments, creates the objects, runs them and returns. Equal cases with other
  values are rows of a table, not a long chain of `else if`.

## 7. Loops and algorithms

- C-701 **(tool)** An algorithm goes over the elements, its name says what happens: `std::for_each`, `std::find_if`, `std::any_of`, `std::count_if`,
  `std::accumulate`. Programs from before lecture 106 keep `for (const std::string &name : names)`. Later it is right for the pairs of a map with
  `const auto &[name, count]`, for the entries of a folder and where the body has a `continue`, `break` or `return`.
- C-702 **(tool)** A lambda names what it captures: `[this, &count]`, not `[&]`. It takes classes as `const T &`, its parameter is named like the element, and it has
  a return type only when it needs one. The start value of `std::accumulate` has the type of the result: `0.0` for a `double`,
  because with `0` the sum loses what stands behind the point, and no compiler says so.
- C-703 **(tool)** Use `std::min`, `std::max` and `std::clamp`, not a comparison of your own.
- C-704 **(tool)** `auto` is for a stored lambda and for the names of a pair (`const auto &[name, account]`). Every other type is written, also the parameters of a
  lambda.
- C-705 **(tool)** A search result is checked with `if` before it is used, not with `?:`.
- C-706 **(tool)** A `for` with an index is right where the index matters, a `while` for input and where no end is known. The step stands in the body, and no body is
  empty. `do` and `goto` are not used. From lecture 55 on a loop counts from 0, `worker = 0; worker < workerCount`, and from 1 only where the
  number is printed or calculated with.
- C-707 **(tool)** `cbegin()` and `cend()` where nothing is written: `std::count(names.cbegin(), names.cend(), name)`. `begin()` and `end()` are for `std::sort`,
  `std::remove_if`, `erase`, a target and an iterator that changes its element.

## 8. Names and types

- C-801 **(tool)** Full words: `message`, `buffer`, `length`, `index`, never `msg`, `buf`, `len`, `idx`, `it`, `res`, no `m_` and no type in the name.
  The result of a search is `iterator` or `orderIterator`, a `std::lock_guard` is `guard` and a `std::unique_lock` is `lock`. A value in another form
  is `levelAsString`, not `levelStr` or `levelText`. An acronym has one form: `calculateCRC16`, and `Id`, `Url`, `Json` are words.
- C-802 **(tool)** Limits are `MAXIMUM_` and `MINIMUM_`, never `MAX` or `MIN`, also at the end of a name.
- C-803 **(tool)** No unit in a variable name, the comment or the type says it: `goal; // in minutes`, not `goalMinutes`. Numbers that are called `minutes` or `cents` are
  the thing itself. Time is a `std::chrono` type. A time constant ends in `_PERIOD_MSEC`, `_TIMEOUT_MSEC` or `_DELAY_MSEC`.
- C-804 **(tool)** A `bool` is an adjective or a participle: `open`, `connected`, not `isOpen`, `hasStarted` or `openFlag`. A question to an object is `getOpen()`. `is` is
  for functions and lambdas that test their argument, `has` is not used.
- C-805 **(tool)** A lookup names its key: `getItemWithName(name)`, not `getItem(name)`, `getItemOf(name)`, `findItem` or `getItemByName`. The key is
  the last parameter, also behind a list and also an enum: `getInvoiceWithCustomer(invoices, customer)`, `getCheapestWithCategory(products,
  category)`.
- C-806 **(tool)** No `unsigned`, `long` or `short`. Use `std::size_t`, with its `std::`, for sizes and `uint8_t` to `int64_t` where the size matters.
- C-807 **(tool)** Two values of one kind are `first` and `second`, `testTank` and `anotherTank`, not `valueA` and `valueB` and not `tank1`.
- C-808 **(tool)** Types and files are `PascalCase`, functions and variables `camelCase`, constants of a header `UPPER_SNAKE`.
- C-809 **(tool)** Containers are plural, a number of things ends in `Count`: `orderCount`, not `numberOfOrders` or `numOrders`.
- C-810 **(tool)** The work has fixed verbs: `sendX`, `createX`, `removeX`, `takeX`, `processX`, `initialize`, `cleanUp`, `maintain`. What arrives is
  `receivedX`, and `onReceivedX` answers it. A copy of a member is `currentX`. What changes nothing and only gives a value is no work, it is `getX`:
  `getInventoryText()`, not `listInventory()`, and `getWarmDayCount(temperatures)`, not `countWarmDays(temperatures)`.
  Wrong: `update()`, `doWork()`, `handleOrder()`

## 9. Constants, enums, errors and output

- C-901 **(tool)** A constant in a header is `constexpr`, without `static`. A constant that belongs to one class stands in the class as
  `static constexpr int Limit = 8; // most orders of one day`.
- C-902 **(tool)** A constant stands where it is needed: in the header when others need it, in the function when one function needs it, and at the
  top of the source when only this source needs it. There it is `static constexpr int RowLength = 8; // cells of a row`, a table is `static const`. In a
  function it is `static constexpr int dayCount = 7;`. Wrong: `constexpr int DAY_COUNT = 7;` in a function,
  and a `const` where the value is known when the program is built: `const bool open = true;`. This holds for numbers, `bool`, enums and a `std::array`
  of them. A `std::string` and a `std::vector` get their memory while the program runs, so they stay `const`.
- C-903 **(tool)** An enum is `enum class NameType : uint8_t`. Its name ends in `Type`, its first value is `UNKNOWN = 0`, or `DISABLED = 0` where nothing can be
  unknown. Every value has its number, its comment and a comma, also the last one: `PAID = 2, // paid, not sent`. Three other forms: an enum of keys ends in
  `Key` and has bare names, flags are `1 << 0`, `1 << 1` without `UNKNOWN`, and an enum that is never stored, sent or converted, such as the screens of a
  menu, has no number and any name.
- C-904 **(tool)** No exceptions. A failure is a `bool`, an empty value or a value of a status enum.
- C-905 **(tool)** Output goes to `std::cout`, errors go to `std::cerr`. No `printf`. A class that calculates never prints, only `main` or one class called `Terminal`
  does: `fill` returns `false`, and `main` tells the user.
- C-906 **(tool)** Random numbers start from a fixed seed, so that every run is the same.
- C-909 **(tool)** Every constant outside a function has its comment with the unit behind it. A table of several lines may have it above.
- C-910 A project with several classes has `include/Settings.h` for its limits and everything else that somebody may tune: one constant on a line with its comment and
  unit, each group below a block comment. What one function needs stays in the function.
- C-911 **(tool)** No `#define` for a value. A constant that follows from another one is calculated: `WEEK_LENGTH = 7 * DAY_LENGTH`. It has the type of its user. A
  text is `extern const std::string DefaultName;` in the header with its value in the source. What must hold between constants is a `static_assert` below
  `// check settings`.
- C-912 **(tool)** The converters stand after their enum, first `fromColorType(ColorType colorType)`, a `switch`, then `toColorType(const std::string
  &colorType)`, a chain of `if` with `return ColorType::UNKNOWN;` at its end, never a map. The parameter has the name of the type. One direction alone
  may be called `getText`, its parameter has the name of the type too: `getText(ColorType colorType)`. Inside the program a value is the enum, never
  its text or its number, and the tests ask for every value. They also ask `toColorType` for texts that are no value: another word, capital
  letters, a blank in front and an empty text, each gives `UNKNOWN`. So an enum with a converter stands in a header and never in `main.cpp`.
  A direction that the program does not need is not written (D-110).
- C-913 **(tool)** A function that gives fixed texts returns a `std::string_view`, never a `const char *`. A text that the program writes at more than one place is a
  constant.

## 10. How the code is divided

- D-101 One class, one subject. When its comment needs "and", it is two classes. The comment also says its limits: `A full queue refuses new orders.`
- D-102 Before something is written, the project is searched for it. A helper that two files need is shared, and there is no second way to do one thing.
- D-103 A function checks, copies, calculates, changes, notifies and gives its result, in this order. What can fail comes before what changes something.
- D-104 A constructor does not fail. Work that can fail has a function of its own that returns a `bool`.
- D-105 One object owns a file, a thread or a lock and gives it back in its destructor. Who creates two objects also connects them.
- D-106 What can be calculated is not kept, and no flag repeats what another member says already.
- D-107 A setter exists only when somebody has to change the value.
- D-108 A record that is copied and assigned is a value class: getters, no setters, members without `const`.
- D-109 A value class has one `operator<<` below it, when a program prints its fields.
- D-110 **(tool)** What nobody uses is removed: a function, a constant, a parameter, an include. The tool finds the includes.
- D-111 The result of writing a file is checked. A file with the data of the program is replaced as a whole: write a new one, then rename it.
- D-112 The lock is the first member. It is held for a short block, and nobody else is called under it. A `const` member needs no lock.

## 11. Tests

- T-101 **(tool)** Tests use Catch2 and include only `<catch2/catch_all.hpp>`.
- T-102 **(tool)** A file with a fixture uses it in every test: `TEST_CASE_METHOD(TestCounter, "Counter starts at zero", "[Counter][testStart]")`. A plain
  `TEST_CASE` is right for a file without a fixture, whose tests need one small object that each creates itself.
- T-103 **(tool)** A test name is a sentence with a capital letter and no full stop. The first tag is the class, the second is `test` and the
  subject: `[Counter][testStart]`. The fixture of `test_Counter.cpp` is `TestCounter`, a double is `MockClock`.
- T-104 **(tool)** Only `REQUIRE` and `REQUIRE_FALSE`. "Is not" is `REQUIRE_FALSE(first == second)`.
- T-105 **(tool)** No `GENERATE`. Many inputs stand in a table, and `std::for_each` walks through it.
- T-106 **(tool)** A size is compared with a value of its type: `items.size() == static_cast<std::size_t>(3)`.
- T-107 **(tool)** The body of a test uses the members of the fixture without `this->`.
- T-108 **(tool)** A test never sleeps. It waits for a condition with a limit, or it moves its own clock.
- T-109 Every change comes with a test that fails without it. For a limit the test asks for the last value that is allowed and for the first one
  that is not. A text or a table with mistakes has exactly one mistake in each row, otherwise the second one hides the first. For an order the
  test has values that another rule would sort in another way, and two that are equal.
- T-110 Before CMake is taught, a folder holds `catch_amalgamated.hpp`, `catch_amalgamated.cpp` and `LICENSE.txt` of
  `dep/Catch2`, unchanged, and `catch2/catch_all.hpp` with the one line `#include "../catch_amalgamated.hpp"`. The check
  leaves exactly these files alone, and T-101 holds from the first test on. Later, files for tests stand in `tests/test_data`, and a helper that
  two test files need in `tests/test_Helpers.h`. A test writes only into the build folder.
- T-111 **(tool)** A test reads an element with `names.at(0)`, not with `names[0]` or `names[index]`, so that a wrong index fails and is seen.
- T-112 **(tool)** A fixture has its comment and constructor, the block of its deleted members, constants, helpers and members, in this order. What
  stands below the deleted members is `protected`, and what no test changes is `const`. Two fixtures of a file that have the same members get a base:
  `GenericTestGame` holds the game and reads the world, `TestLock` derives from it and gives it the text of its world.
- T-113 **(tool)** The tested value stands on the left: `REQUIRE(tank.getLevel() == 5);`. What was found is asserted before it is used, `CAPTURE(row)` shows the value of
  a loop, and decimal numbers are compared with `Catch::Approx`, not with two limits. A `SECTION` is for variants of one preparation.
- T-114 **(tool)** Every project has its own tests, from the lecture on that teaches them.

```cpp
    // delete copy and move operators
    TestCounter(const TestCounter &) = delete;
    TestCounter &operator=(const TestCounter &) = delete;
    TestCounter(TestCounter &&) = delete;
    TestCounter &operator=(TestCounter &&) = delete;
```

## 12. Commits

- G-101 One commit for one file, or for a header with its source. Every commit builds.
- G-102 The first line is `Name: What it does`, an order with at most 72 characters, for example `Counter: Stop at the limit`. The name is the file without its ending.
- G-103 One line and no more: no list, no story below it, no signature, no word about tools.
- G-104 The order is settings, definitions, classes, program, tests, and each commit is the smallest change that does it.
