#include "../include/Fields.h"

#include <sstream>

namespace fields::Fields {

std::vector<std::string> getFields(const std::string &line, const char separator)
{
    // read from the line as from a file
    std::istringstream input(line);

    // the third argument says where a part ends
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(input, field, separator)) {
        fields.push_back(field);
    }

    // getline gives no part after a separator at the end
    if (!line.empty() && line.back() == separator) {
        fields.push_back(std::string());
    }

    return fields;
}

std::optional<int> getNumber(const std::string &text)
{
    std::istringstream input(text);

    // fails without a number at the start, or if it is too large
    int number = 0;
    if (!(input >> number)) {
        return std::nullopt;
    }

    // one more character means: not only a number
    char rest = ' ';
    if (input >> rest) {
        return std::nullopt;
    }

    return number;
}

} // namespace fields::Fields
