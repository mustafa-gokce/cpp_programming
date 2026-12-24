#include "../include/Employee.h"

namespace pointer::Employee {

Employee::Employee(const std::string &name, const std::string &phoneNumber, const Employee *manager)
    : name(name)
    , phoneNumber(phoneNumber)
    , manager(manager)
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

const Employee *Employee::getManager() const
{
    // expose the manager, nullptr when there is none
    return this->manager;
}

} // namespace pointer::Employee
