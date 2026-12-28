#include <iostream>
#include <string>
#include <string_view>

#include "include/SettingLine.h"

int main()
{
    // a text in quotes needs no std::string
    std::cout << string_views::SettingLine::getValue("volume = 70") << '\n';

    // the views show parts of line, no character is copied
    std::string line = "room = kitchen";
    const std::string_view name = string_views::SettingLine::getName(line);
    const std::string_view value = string_views::SettingLine::getValue(line);
    std::cout << name << " is " << value << '\n';

    // a copy that stays when line gets another text
    const std::string firstRoom(value);
    line = "room = bedroom";
    std::cout << "first room: " << firstRoom << '\n';
}
