#include <iostream>
#include <string>

int main()
{
    // the person types the real values, a std::string starts empty by itself
    int age = 0;
    std::string name;

    // age must be readable, it is checked like every number
    std::cout << "Type your age: ";
    if (!(std::cin >> age)) {
        std::cerr << "I cannot read that as an age\n";
        return 1;
    }

    // name must be readable, std::ws skips the new line that >> has left behind
    std::cout << "Type your full name: ";
    if (!std::getline(std::cin >> std::ws, name)) {
        std::cerr << "I cannot read a name\n";
        return 1;
    }

    // one sentence with both values
    std::cout << name << " is " << age << "\n";
}
