#include "../include/SettingLine.h"

#include <cstddef>

namespace string_views::SettingLine {

static constexpr char Separator = '='; // mark between the name and the value

std::string_view getTrimmed(const std::string_view text)
{
    // text must have a character that is no blank
    const std::size_t first = text.find_first_not_of(' ');
    if (first == std::string_view::npos) {
        return {};
    }

    // there is a first character, so there is a last one too
    const std::size_t last = text.find_last_not_of(' ');

    // a part of a view is a view too, nothing is copied
    return text.substr(first, last - first + 1);
}

std::string_view getName(const std::string_view line)
{
    // npos as the length means: up to the end
    return getTrimmed(line.substr(0, line.find(Separator)));
}

std::string_view getValue(const std::string_view line)
{
    // separator must be there, without it the line has no value
    const std::size_t separator = line.find(Separator);
    if (separator == std::string_view::npos) {
        return {};
    }

    // the value is the part behind the separator
    return getTrimmed(line.substr(separator + 1));
}

} // namespace string_views::SettingLine
