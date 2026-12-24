#include <iostream>
#include <string>
#include <utility>

#include "include/PhoneBook.h"

int main()
{
    // added in no special order
    phone_book::PhoneBook::PhoneBook book;
    book.setNumber("Carl", "555-0177");
    book.setNumber("Anna", "555-0101");
    book.setNumber("Ben", "555-0142");

    // each entry is a pair, here with its full type
    std::cout << "Full type:\n";
    for (const std::pair<const std::string, std::string> &entry : book.getNumbers()) {
        std::cout << entry.first << ": " << entry.second << '\n';
    }

    // the compiler writes the type, we name both parts
    std::cout << "With auto:\n";
    for (const auto &[name, number] : book.getNumbers()) {
        std::cout << name << ": " << number << '\n';
    }
}
