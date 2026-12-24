#ifndef POINTER_EMPLOYEE_H
#define POINTER_EMPLOYEE_H

#include <string>

namespace pointer::Employee {

// one employee of a company
class Employee
{
public:
    /*
     * Create an employee with a name and a phone number.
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
    std::string name;        // shown to people
    std::string phoneNumber; // kept as text
};

} // namespace pointer::Employee

#endif // POINTER_EMPLOYEE_H
