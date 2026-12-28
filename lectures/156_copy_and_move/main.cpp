#include <iostream>
#include <string>
#include <utility>

#include "include/TemporaryFile.h"

/*
 * Print the path and the text of a file.
 */
void printFile(const std::string &name, const copy_and_move::TemporaryFile::TemporaryFile &file);

int main()
{
    // one object, one file, not const because it gives the file away later
    copy_and_move::TemporaryFile::TemporaryFile draft("first draft");

    // change a copy, it ends with this block
    {
        copy_and_move::TemporaryFile::TemporaryFile copy = draft;
        copy.setText("changed copy");
        printFile("copy", copy);
    }

    // the draft must still have its text
    printFile("draft", draft);

    // hand the draft over to the archive, and look at both
    const copy_and_move::TemporaryFile::TemporaryFile archive = std::move(draft);
    printFile("archive", archive);
    printFile("draft", draft);

    // one number for all objects, asked without an object
    const int createdCount = copy_and_move::TemporaryFile::TemporaryFile::getCreatedCount();
    std::cout << "files created: " << createdCount << '\n';
}

void printFile(const std::string &name, const copy_and_move::TemporaryFile::TemporaryFile &file)
{
    std::cout << name << ": [" << file.getPath() << "] " << file.getText() << '\n';
}
