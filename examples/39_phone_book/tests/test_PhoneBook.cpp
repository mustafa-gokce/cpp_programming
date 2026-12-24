#include <cstddef>
#include <map>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../include/PhoneBook.h"

// an empty phone book and an empty map
class TestPhoneBook
{
public:
    phone_book::PhoneBook::PhoneBook book;      // our class
    std::map<std::string, std::string> numbers; // a plain map
};

TEST_CASE_METHOD(TestPhoneBook, "A name has the number that was set", "[PhoneBook][testNumber]")
{
    book.setNumber("Anna", "555-0101");

    REQUIRE(book.getNumberOrEmpty("Anna") == "555-0101");
}

TEST_CASE_METHOD(TestPhoneBook, "Setting a name again changes its number", "[PhoneBook][testNumber]")
{
    book.setNumber("Anna", "555-0101");
    book.setNumber("Anna", "555-0199");

    REQUIRE(book.getNumberOrEmpty("Anna") == "555-0199");
    REQUIRE(book.getCount() == static_cast<std::size_t>(1));
}

TEST_CASE_METHOD(TestPhoneBook,
                 "Asking for an unknown name adds nothing",
                 "[PhoneBook][testUnknown]")
{
    REQUIRE(book.getNumberOrEmpty("Carl").empty());
    REQUIRE(book.getCount() == static_cast<std::size_t>(0));
}

TEST_CASE_METHOD(TestPhoneBook, "Square brackets add an unknown key", "[PhoneBook][testBrackets]")
{
    REQUIRE(numbers["Carl"].empty());
    REQUIRE(numbers.count("Carl") == static_cast<std::size_t>(1));
}

TEST_CASE_METHOD(TestPhoneBook, "All entries come sorted by name", "[PhoneBook][testOrder]")
{
    book.setNumber("Ben", "555-0142");
    book.setNumber("Anna", "555-0101");
    std::vector<std::string> names;

    // the loop takes one entry after the other
    for (const auto &[name, number] : book.getNumbers()) {
        names.push_back(name);
    }

    REQUIRE(names == std::vector<std::string>{"Anna", "Ben"});
}
