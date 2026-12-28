#include <iostream>

#include "include/TemporaryFile.h"

int main()
{
    // two objects, two files
    const copy_and_move::TemporaryFile::TemporaryFile draft("first draft");
    const copy_and_move::TemporaryFile::TemporaryFile notes("some notes");
    std::cout << draft.getPath() << '\n';
    std::cout << notes.getPath() << '\n';

    // one number for all objects, asked without an object
    const int createdCount = copy_and_move::TemporaryFile::TemporaryFile::getCreatedCount();
    std::cout << "files created: " << createdCount << '\n';
}
