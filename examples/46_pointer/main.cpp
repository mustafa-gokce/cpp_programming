#include <iostream>

#include "include/Employee.h"

int main()
{
    // clara has no manager: nullptr means no object
    const pointer::Employee::Employee clara("Clara", "555-0100", nullptr);
    const pointer::Employee::Employee anna("Anna", "555-0101", &clara);
    const pointer::Employee::Employee ben("Ben", "555-0102", &anna);

    // start with the manager of ben
    const pointer::Employee::Employee *manager = ben.getManager();

    // check the pointer before it is used
    while (manager != nullptr) {
        std::cout << manager->getName() << ' ' << manager->getPhoneNumber() << '\n';
        manager = manager->getManager();
    }
}
