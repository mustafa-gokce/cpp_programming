#include "../include/PhoneBook.h"

namespace phone_book::PhoneBook {

std::string PhoneBook::getNumberWithNameOrEmpty(const std::string &name) const
{
    // name must be known, count is 1 then, else 0
    if (this->numbers.count(name) == 0) {
        return {};
    }

    // at reads and never adds a name
    return this->numbers.at(name);
}

std::optional<std::string> PhoneBook::getNumberWithName(const std::string &name) const
{
    // name must be known, find gives cend() for any other one
    const std::map<std::string, std::string>::const_iterator iterator = this->numbers.find(name);
    if (iterator == this->numbers.cend()) {
        return std::nullopt;
    }

    // second is the number of the pair
    return iterator->second;
}

void PhoneBook::setNumber(const std::string &name, const std::string &number)
{
    // [] adds the name or finds it
    this->numbers[name] = number;
}

const std::map<std::string, std::string> &PhoneBook::getNumbers() const
{
    // expose the names with their numbers
    return this->numbers;
}

std::size_t PhoneBook::getCount() const
{
    // expose the number of entries
    return this->numbers.size();
}

} // namespace phone_book::PhoneBook
