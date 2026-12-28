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
    static constexpr double power = 1.2378;
    static constexpr int digitCount = 3;

    // the type of the argument selects the function
    std::cout << "room: " << overloading::ValueText::getText(room) << '\n';
    std::cout << "persons: " << overloading::ValueText::getText(personCount) << '\n';
    std::cout << "window open: " << overloading::ValueText::getText(windowOpen) << '\n';

    // two digits, or as many as the call says, here for the heater power in kilowatts
    std::cout << "temperature: " << overloading::ValueText::getText(temperature) << '\n';
    std::cout << "power: " << overloading::ValueText::getText(power, digitCount) << '\n';
}
