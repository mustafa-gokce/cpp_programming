#include "../include/Employee.h"

namespace pointer::Employee {

Employee::Employee(const std::string &name, const std::string &phoneNumber)
    : name(name)
    , phoneNumber(phoneNumber)
{}

std::string Employee::getName() const
{
    return this->name;
}

std::string Employee::getPhoneNumber() const
{
    return this->phoneNumber;
}

} // namespace pointer::Employee
