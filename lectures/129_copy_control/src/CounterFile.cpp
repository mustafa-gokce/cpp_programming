#include "../include/CounterFile.h"

namespace counter_file::CounterFile {

CounterFile::CounterFile(const std::string &path)
    : file(path)
    , count(0)
{}

CounterFile::~CounterFile() = default;

bool CounterFile::add()
{
    // number must be in the file at once, otherwise it does not count
    const int next = this->count + 1;
    this->file << next << '\n' << std::flush;
    if (!this->file) {
        return false;
    }

    // the file has the number, so it counts
    this->count = next;

    // the step was counted
    return true;
}

int CounterFile::getCount() const
{
    // expose the count
    return this->count;
}

} // namespace counter_file::CounterFile
