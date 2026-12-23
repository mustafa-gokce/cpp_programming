#include "TextTools.h"

namespace words {

std::size_t getWordCount(const std::string &text)
{
    // count every character that starts a word
    std::size_t wordCount = 0;
    for (std::size_t index = 0; index < text.size(); ++index) {
        // a word starts at index 0 or behind a space, no character stands before index 0
        const bool separated = index == 0 || text[index - 1] == ' ';
        if (separated && text[index] != ' ') {
            ++wordCount;
        }
    }

    // expose the number of words
    return wordCount;
}

std::string getUserName(const std::string &address)
{
    // address must have an @, npos means that find has found none
    const std::size_t atPosition = address.find('@');
    if (atPosition == std::string::npos) {
        return {};
    }

    // cut from index 0, as many characters as stand before the @
    return address.substr(0, atPosition);
}

} // namespace words
