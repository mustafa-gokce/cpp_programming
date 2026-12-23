#include <iostream>
#include <string>

/*
 * Get the full name from a first and a second name.
 */
[[nodiscard]] std::string getFullName(const std::string &first, const std::string &second);

int main()
{
    // greet the person with the full name
    const std::string firstName = "Ada";
    const std::string familyName = "Lovelace";
    const std::string fullName = getFullName(firstName, familyName);
    std::cout << "Hello, " << fullName << "!\n";

    // say the age in a sentence
    const int age = 36;
    const std::string sentence = fullName + " is " + std::to_string(age) + " years old.";
    std::cout << sentence << "\n";
}

std::string getFullName(const std::string &first, const std::string &second)
{
    return first + " " + second;
}
