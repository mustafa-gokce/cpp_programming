#include <iostream>
#include <string>

int main()
{
    std::string firstName = "Ada";
    std::string familyName = "Lovelace";
    std::string fullName = firstName + " " + familyName;
    std::cout << "Hello, " << fullName << "!\n";

    int age = 36;
    std::string sentence = fullName + " is " + std::to_string(age) + " years old.";
    std::cout << sentence << "\n";
}
