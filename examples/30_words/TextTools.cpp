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

} // namespace words
