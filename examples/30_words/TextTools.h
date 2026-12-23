#ifndef WORDS_TEXT_TOOLS_H
#define WORDS_TEXT_TOOLS_H

#include <cstddef>
#include <string>

namespace words {

/*
 * Get the number of words in the text.
 * Words are separated by one or more spaces.
 */
[[nodiscard]] std::size_t getWordCount(const std::string &text);

/*
 * Get the user name of an address, the part before the first @.
 * An address without @ gives an empty text.
 */
[[nodiscard]] std::string getUserName(const std::string &address);

} // namespace words

#endif // WORDS_TEXT_TOOLS_H
