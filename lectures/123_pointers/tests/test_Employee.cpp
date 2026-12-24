#include <catch2/catch_all.hpp>

#include "../include/Employee.h"

class TestEmployee
{
public:
    /*
     * Employee test fixture.
     * It has an employee and the manager of this employee, who has no manager.
     */
    TestEmployee()
        : manager("Clara", "555-0100", nullptr)
        , employee("Anna", "555-0101", &this->manager)
    {}

public:
    const pointer::Employee::Employee manager;  // employee without a manager
    const pointer::Employee::Employee employee; // employee with this manager
};

TEST_CASE_METHOD(TestEmployee, "An employee keeps the name", "[Employee][testName]")
{
    REQUIRE(employee.getName() == "Anna");
}

TEST_CASE_METHOD(TestEmployee, "An employee keeps the phone number", "[Employee][testPhoneNumber]")
{
    REQUIRE(employee.getPhoneNumber() == "555-0101");
}

TEST_CASE_METHOD(TestEmployee, "An employee points to the manager", "[Employee][testManager]")
{
    REQUIRE(employee.getManager() == &manager);
}

TEST_CASE_METHOD(TestEmployee, "No manager means nullptr", "[Employee][testManager]")
{
    REQUIRE(manager.getManager() == nullptr);
}
