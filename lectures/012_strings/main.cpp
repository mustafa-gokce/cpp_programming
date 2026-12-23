#include <iostream>
#include <string>

int main()
{
    const std::string firstName = "Ada";
    const std::string familyName = "Lovelace";
    const std::string fullName = firstName + " " + familyName;
    std::cout << "Hello, " << fullName << "!\n";

    const int age = 36;
    const std::string sentence = fullName + " is " + std::to_string(age) + " years old.";
    std::cout << sentence << "\n";
}
