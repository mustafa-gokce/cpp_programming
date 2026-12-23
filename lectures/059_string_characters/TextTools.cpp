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

} // namespace words
