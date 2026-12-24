#include "../include/PhoneBook.h"

namespace phone_book::PhoneBook {

void PhoneBook::setNumber(const std::string &name, const std::string &number)
{
    // [] adds the name or finds it
    this->numbers[name] = number;
}

std::string PhoneBook::getNumberOrEmpty(const std::string &name) const
{
    // count is 1 for a known name, else 0
    if (this->numbers.count(name) == 0) {
        return std::string();
    }

    // at reads and never adds a name
    return this->numbers.at(name);
}

std::optional<std::string> PhoneBook::getNumber(const std::string &name) const
{
    // find gives the position of the name
    const std::map<std::string, std::string>::const_iterator found = this->numbers.find(name);

    // end means that the name is not there
    if (found == this->numbers.end()) {
        return std::nullopt;
    }

    // second is the number of the pair
    return found->second;
}

const std::map<std::string, std::string> &PhoneBook::getNumbers() const
{
    return this->numbers;
}

std::size_t PhoneBook::getCount() const
{
    return this->numbers.size();
}

} // namespace phone_book::PhoneBook
