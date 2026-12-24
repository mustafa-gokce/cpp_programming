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

    // expose the fields
    return fields;
}

} // namespace fields::Fields
