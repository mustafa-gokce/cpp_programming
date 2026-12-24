#include "../include/CounterFile.h"

namespace counter_file::CounterFile {

CounterFile::CounterFile(const std::string &path)
    : file(path)
    , count(0)
{}

bool CounterFile::add()
{
    // write the next number at once
    const int next = this->count + 1;
    this->file << next << '\n' << std::flush;

    // not written, so not counted
    if (!this->file) {
        return false;
    }

    this->count = next;
    return true;
}

int CounterFile::getCount() const
{
    return this->count;
}

} // namespace counter_file::CounterFile
