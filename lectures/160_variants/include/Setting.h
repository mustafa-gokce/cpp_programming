#ifndef VARIANTS_SETTING_H
#define VARIANTS_SETTING_H

#include <string>
#include <variant>

namespace variants::Setting {

/*
 * Setting with a name and a value of one of three types.
 */
struct Setting
{
    const std::string name;                     // name of the setting, for example volume
    std::variant<bool, int, std::string> value; // on or off, a number or a text
};

/*
 * Create a setting from a name and the text of its value.
 * The texts on and off become a bool, and a whole number that fits becomes an int.
 * Everything else stays a text.
 */
[[nodiscard]] Setting createSetting(const std::string &name, const std::string &text);

/*
 * Get the value of a setting as a text.
 */
[[nodiscard]] std::string getText(const Setting &setting);

/*
 * Get a value as a text.
 * There is one function for each type of the variant.
 * All of them give a std::string, because std::visit needs one type of result.
 */
[[nodiscard]] std::string getText(bool value);
[[nodiscard]] std::string getText(int value);
[[nodiscard]] std::string getText(const std::string &value);

} // namespace variants::Setting

#endif // VARIANTS_SETTING_H
