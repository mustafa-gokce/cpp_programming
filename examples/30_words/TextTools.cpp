#include "TextTools.h"

namespace words {

std::size_t getWordCount(const std::string &text)
{
    std::size_t wordCount = 0;
    for (std::size_t index = 0; index < text.size(); ++index) {
        // the first character has no character before it, so the index 0 is asked first
        const bool afterSpace = index == 0 || text[index - 1] == ' ';

        // a word starts where a character that is no space follows a space
        if (afterSpace && text[index] != ' ') {
            ++wordCount;
        }
    }
    return wordCount;
}

} // namespace words
