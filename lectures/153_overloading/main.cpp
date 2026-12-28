#include <iostream>
#include <string>

#include "include/ValueText.h"

int main()
{
    // the values of one room, each of another type
    const std::string room = "kitchen";
    static constexpr int personCount = 4;
    static constexpr bool windowOpen = true;
    static constexpr double temperature = 21.5;

    // the type of the argument selects the function
    std::cout << "room: " << overloading::ValueText::getText(room) << '\n';
    std::cout << "persons: " << overloading::ValueText::getText(personCount) << '\n';
    std::cout << "window open: " << overloading::ValueText::getText(windowOpen) << '\n';
    std::cout << "temperature: " << overloading::ValueText::getText(temperature) << '\n';
}
