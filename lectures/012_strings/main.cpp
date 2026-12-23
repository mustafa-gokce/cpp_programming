#include <iostream>
#include <string>

int main()
{
    // greet the person with the full name
    const std::string firstName = "Ada";
    const std::string familyName = "Lovelace";
    const std::string fullName = firstName + " " + familyName;
    std::cout << "Hello, " << fullName << "!\n";

    // say the age in a sentence
    const int age = 36;
    const std::string sentence = fullName + " is " + std::to_string(age) + " years old.";
    std::cout << sentence << "\n";
}
