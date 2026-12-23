#include <iostream>
#include <string>

int main()
{
    // the person types the real values, a std::string starts empty by itself
    int age = 0;
    std::string name;

    // the age first, checked like every number
    std::cout << "Type your age: ";
    if (!(std::cin >> age)) {
        std::cerr << "I cannot read that as an age\n";
        return 1;
    }

    // >> left the new line behind: std::ws skips it, so getline reads the whole name
    std::cout << "Type your full name: ";
    if (!std::getline(std::cin >> std::ws, name)) {
        std::cerr << "I cannot read a name\n";
        return 1;
    }

    // one sentence with both values
    std::cout << name << " is " << age << "\n";
}
