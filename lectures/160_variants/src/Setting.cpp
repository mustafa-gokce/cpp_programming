#include "../include/Setting.h"

#include <sstream>

namespace variants::Setting {

Setting createSetting(const std::string &name, const std::string &text)
{
    // the texts on and off are a bool
    if (text == "on" || text == "off") {
        return Setting{name, text == "on"};
    }

    // a number with nothing behind it is an int
    std::istringstream input(text);
    int number = 0;
    char rest = ' ';
    if (input >> number && !(input >> rest)) {
        return Setting{name, number};
    }

    // expose everything else as a text
    return Setting{name, text};
}

std::string getText(const Setting &setting)
{
    // expose the text, the lambda is called with the value that is inside
    return std::visit([](const auto &value) { return getText(value); }, setting.value);
}

std::string getText(const bool value)
{
    // expose the word for the value
    return value ? "on" : "off";
}

std::string getText(const int value)
{
    // expose the digits of the number
    return std::to_string(value);
}

std::string getText(const std::string &value)
{
    // expose the text between quotation marks
    return "'" + value + "'";
}

} // namespace variants::Setting
