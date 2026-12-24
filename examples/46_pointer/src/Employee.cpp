#include "../include/Employee.h"

namespace pointer::Employee {

Employee::Employee(const std::string &name, const std::string &phoneNumber, const Employee *manager)
    : name(name)
    , phoneNumber(phoneNumber)
    , manager(manager)
{}

std::string Employee::getName() const
{
    return this->name;
}

std::string Employee::getPhoneNumber() const
{
    return this->phoneNumber;
}

const Employee *Employee::getManager() const
{
    return this->manager;
}

} // namespace pointer::Employee
