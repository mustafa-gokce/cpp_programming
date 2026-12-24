#ifndef PHONE_BOOK_PHONE_BOOK_H
#define PHONE_BOOK_PHONE_BOOK_H

#include <cstddef>
#include <map>
#include <optional>
#include <string>

namespace phone_book::PhoneBook {

/*
 * Phone numbers that are found by name.
 */
class PhoneBook
{
public:
    /*
     * Get the number of a name.
     * An unknown name gives an empty text.
     */
    [[nodiscard]] std::string getNumberWithNameOrEmpty(const std::string &name) const;

    /*
     * Get the number of a name with one search.
     * An unknown name gives an empty optional.
     */
    [[nodiscard]] std::optional<std::string> getNumberWithName(const std::string &name) const;

    /*
     * Add a name with its number.
     * A name that is there gets the new number.
     */
    void setNumber(const std::string &name, const std::string &number);

    /*
     * Get all names with their numbers, sorted by name.
     */
    [[nodiscard]] const std::map<std::string, std::string> &getNumbers() const;

    /*
     * Get how many names are in the book.
     */
    [[nodiscard]] std::size_t getCount() const;

private:
    std::map<std::string, std::string> numbers; // phone numbers by name
};

} // namespace phone_book::PhoneBook

#endif // PHONE_BOOK_PHONE_BOOK_H
