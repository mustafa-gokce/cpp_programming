#ifndef POINTER_EMPLOYEE_H
#define POINTER_EMPLOYEE_H

#include <string>

namespace pointer::Employee {

// one employee of a company
class Employee
{
public:
    /*
     * Create an employee with a name, a phone number and a manager.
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
    std::string name;        // shown to people
    std::string phoneNumber; // kept as text
    const Employee *manager; // not owned, may be nullptr
};

} // namespace pointer::Employee

#endif // POINTER_EMPLOYEE_H
