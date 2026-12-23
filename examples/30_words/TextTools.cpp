#include "TextTools.h"

namespace words {

std::size_t getWordCount(const std::string &text)
{
    std::size_t wordCount = 0;
    for (std::size_t index = 0; index < text.size(); ++index) {
        // index 0 is asked first, because no character stands before it
        const bool canStartWord = index == 0 || text[index - 1] == ' ';

        // a word starts with a character that is no space
        if (canStartWord && text[index] != ' ') {
            ++wordCount;
        }
    }
    return wordCount;
}

std::string getUserName(const std::string &address)
{
    const std::size_t atPosition = address.find('@');

    // npos means that find has found no @
    if (atPosition == std::string::npos) {
        return std::string();
    }

    // cut from index 0, as many characters as stand before the @
    return address.substr(0, atPosition);
}

} // namespace words
