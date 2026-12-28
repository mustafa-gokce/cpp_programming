#include "../include/TemporaryFile.h"

#include <fstream>
#include <stdexcept>
#include <system_error>

namespace copy_and_move::TemporaryFile {

// the definition: this number exists once, also when there is no object
int TemporaryFile::createdCount = 0;

TemporaryFile::TemporaryFile(const std::string &text)
    : path(TemporaryFile::getNextPath())
{
    // write the text at once
    std::ofstream file(this->path);
    file << text << std::flush;

    // the file must hold the text, a constructor has no result that could say so
    if (!file) {
        throw std::runtime_error("cannot write " + this->path.string());
    }
}

TemporaryFile::~TemporaryFile()
{
    // a file that is gone already is no problem here
    std::error_code error;
    std::filesystem::remove(this->path, error);
}

int TemporaryFile::getCreatedCount()
{
    // expose the number of created files
    return TemporaryFile::createdCount;
}

std::string TemporaryFile::getPath() const
{
    // expose the path
    return this->path.string();
}

std::filesystem::path TemporaryFile::getNextPath()
{
    // count this file, the number makes each name different
    ++TemporaryFile::createdCount;

    // the name carries the number
    return "temporary_" + std::to_string(TemporaryFile::createdCount) + ".txt";
}

} // namespace copy_and_move::TemporaryFile
