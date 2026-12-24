#ifndef POINTER_EMPLOYEE_H
#define POINTER_EMPLOYEE_H

#include <string>

namespace pointer::Employee {

class Employee
{
public:
    /*
     * One employee of a company.
     * The manager is nullptr when there is none.
     */
    explicit Employee(const std::string &name,
                      const std::string &phoneNumber,
                      const Employee *manager);

public:
    /*
     * Get the name.
     */
    [[nodiscard]] std::string getName() const;

    /*
     * Get the phone number.
     */
    [[nodiscard]] std::string getPhoneNumber() const;

    /*
     * Get the manager, or nullptr when there is none.
     */
    [[nodiscard]] const Employee *getManager() const;

private:
    const std::string name;        // name of the employee
    const std::string phoneNumber; // phone number, kept as text
    const Employee *manager;       // manager, not owned, may be nullptr
};

} // namespace pointer::Employee

#endif // POINTER_EMPLOYEE_H
