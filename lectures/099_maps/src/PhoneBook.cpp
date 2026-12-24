#include "../include/PhoneBook.h"

namespace phone_book::PhoneBook {

void PhoneBook::setNumber(const std::string &name, const std::string &number)
{
    // [] adds the name or finds it
    this->numbers[name] = number;
}

std::string PhoneBook::getNumberWithNameOrEmpty(const std::string &name) const
{
    // name must be known, count is 1 then, else 0
    if (this->numbers.count(name) == 0) {
        return {};
    }

    // at reads and never adds a name
    return this->numbers.at(name);
}

std::size_t PhoneBook::getCount() const
{
    // expose the number of entries
    return this->numbers.size();
}

} // namespace phone_book::PhoneBook
