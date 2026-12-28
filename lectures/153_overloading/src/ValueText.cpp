#include "../include/ValueText.h"

#include <iomanip>
#include <sstream>

namespace overloading::ValueText {

std::string getText(const bool value)
{
    // expose the word for the value
    return value ? "yes" : "no";
}

std::string getText(const int value)
{
    // expose the digits of the number
    return std::to_string(value);
}

std::string getText(const double value)
{
    // write the number with two digits behind the point
    static constexpr int digitCount = 2;
    std::ostringstream output;
    output << std::fixed << std::setprecision(digitCount) << value;

    // expose the rounded number
    return output.str();
}

std::string getText(const std::string &value)
{
    // expose the text between quotation marks
    return "'" + value + "'";
}

} // namespace overloading::ValueText
