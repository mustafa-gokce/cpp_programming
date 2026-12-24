#include <cstddef>
#include <map>
#include <optional>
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

TEST_CASE_METHOD(TestPhoneBook, "A known name gives its number", "[PhoneBook][testFind]")
{
    book.setNumber("Anna", "555-0101");

    const std::optional<std::string> number = book.getNumber("Anna");

    REQUIRE(number.has_value());
    REQUIRE(number.value() == "555-0101");
}

TEST_CASE_METHOD(TestPhoneBook, "An unknown name gives no number", "[PhoneBook][testFind]")
{
    book.setNumber("Anna", "555-0101");

    const std::optional<std::string> number = book.getNumber("Carl");

    REQUIRE_FALSE(number.has_value());
    REQUIRE(book.getCount() == static_cast<std::size_t>(1));
}

TEST_CASE_METHOD(TestPhoneBook,
                 "The first position holds the first name",
                 "[PhoneBook][testIterator]")
{
    book.setNumber("Ben", "555-0142");
    book.setNumber("Anna", "555-0101");

    const std::map<std::string, std::string>::const_iterator first = book.getNumbers().begin();

    // * gives the whole pair, -> one part of it
    REQUIRE((*first).first == "Anna");
    REQUIRE(first->second == "555-0101");
}
