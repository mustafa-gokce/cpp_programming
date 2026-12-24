#ifndef FIELDS_FIELDS_H
#define FIELDS_FIELDS_H

#include <optional>
#include <string>
#include <vector>

namespace fields::Fields {

/*
 * Get the parts of a line that stand between the separators.
 * A missing part is an empty text, and an empty line has no parts.
 */
[[nodiscard]] std::vector<std::string> getFields(const std::string &line, char separator);

/*
 * Get the whole number that a text holds, blanks around it are allowed.
 * Any other text, and a number too large for int, give no value.
 */
[[nodiscard]] std::optional<int> getNumber(const std::string &text);

} // namespace fields::Fields

#endif // FIELDS_FIELDS_H
