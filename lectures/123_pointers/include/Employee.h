#ifndef POINTER_EMPLOYEE_H
#define POINTER_EMPLOYEE_H

#include <string>

namespace pointer::Employee {

class Employee
{
public:
    /*
     * One employee of a company.
     */
    explicit Employee(const std::string &name, const std::string &phoneNumber);

public:
    /*
     * Get the name.
     */
    [[nodiscard]] std::string getName() const;

    /*
     * Get the phone number.
     */
    [[nodiscard]] std::string getPhoneNumber() const;

private:
    const std::string name;        // name of the employee
    const std::string phoneNumber; // phone number, kept as text
};

} // namespace pointer::Employee

#endif // POINTER_EMPLOYEE_H
