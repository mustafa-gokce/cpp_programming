#include <iostream>

#include "include/Employee.h"

int main()
{
    // two employees
    const pointer::Employee::Employee anna("Anna", "555-0101");
    const pointer::Employee::Employee ben("Ben", "555-0102");

    // & gives the address of anna
    const pointer::Employee::Employee *current = &anna;

    // * gives the object at that address
    std::cout << (*current).getName() << '\n';

    // -> reaches a member through a pointer
    std::cout << current->getPhoneNumber() << '\n';

    // a pointer can be changed
    current = &ben;
    std::cout << current->getName() << '\n';
    std::cout << current->getPhoneNumber() << '\n';
}
