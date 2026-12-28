#include <algorithm>
#include <iostream>
#include <variant>
#include <vector>

#include "include/Setting.h"

int main()
{
    // one list, three types of values
    const std::vector<variants::Setting::Setting> settings{
        variants::Setting::createSetting("sound", "on"),
        variants::Setting::createSetting("volume", "70"),
        variants::Setting::createSetting("room", "kitchen"),
    };

    // print every setting with its value
    const auto printSetting = [](const variants::Setting::Setting &setting) {
        std::cout << setting.name << ": " << variants::Setting::getText(setting) << '\n';
    };
    std::for_each(settings.cbegin(), settings.cend(), printSetting);

    // print only the numbers, get_if gives nullptr for the other types
    const auto printNumber = [](const variants::Setting::Setting &setting) {
        const int *number = std::get_if<int>(&setting.value);
        if (number != nullptr) {
            std::cout << "number: " << setting.name << " = " << *number << '\n';
        }
    };
    std::for_each(settings.cbegin(), settings.cend(), printNumber);
}
