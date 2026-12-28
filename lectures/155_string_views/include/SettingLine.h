#ifndef STRING_VIEWS_SETTING_LINE_H
#define STRING_VIEWS_SETTING_LINE_H

#include <string_view>

namespace string_views::SettingLine {

/*
 * Get the text without the blanks at its start and its end.
 * The result is a view of the same characters.
 */
[[nodiscard]] std::string_view getTrimmed(std::string_view text);

/*
 * Get the name in a line such as "name = value".
 * A line without = is all name.
 */
[[nodiscard]] std::string_view getName(std::string_view line);

/*
 * Get the value in a line such as "name = value".
 * A line without = has no value, the result is empty.
 */
[[nodiscard]] std::string_view getValue(std::string_view line);

} // namespace string_views::SettingLine

#endif // STRING_VIEWS_SETTING_LINE_H
