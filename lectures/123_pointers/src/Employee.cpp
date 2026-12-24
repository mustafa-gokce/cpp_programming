#include "../include/Employee.h"

namespace pointer::Employee {

Employee::Employee(const std::string &name, const std::string &phoneNumber)
    : name(name)
    , phoneNumber(phoneNumber)
{}

std::string Employee::getName() const
{
    // expose the name
    return this->name;
}

std::string Employee::getPhoneNumber() const
{
    // expose the phone number
    return this->phoneNumber;
}

} // namespace pointer::Employee
