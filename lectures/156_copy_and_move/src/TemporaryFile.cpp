#include "../include/TemporaryFile.h"

#include <fstream>
#include <stdexcept>
#include <system_error>
#include <utility>

namespace copy_and_move::TemporaryFile {

// the definition: this number exists once, also when there is no object
int TemporaryFile::createdCount = 0;

TemporaryFile::TemporaryFile(const std::string &text)
    : path(TemporaryFile::getNextPath())
{
    // the new file gets its text
    this->setText(text);
}

TemporaryFile::~TemporaryFile()
{
    // the file ends together with its object
    this->removeFile();
}

TemporaryFile::TemporaryFile(const TemporaryFile &other)
    : path(TemporaryFile::getNextPath())
{
    // a second file with the same text
    this->setText(other.getText());
}

TemporaryFile &TemporaryFile::operator=(const TemporaryFile &other)
{
    // objects must be different, otherwise there is nothing to copy
    if (this == &other) {
        return *this;
    }

    // this object exists already and keeps its file, only the text changes
    this->setText(other.getText());

    // the object itself is the result, as after every assignment
    return *this;
}

TemporaryFile::TemporaryFile(TemporaryFile &&other) noexcept
    : path(std::move(other.path))
{
    // the other object must not remove the file that is ours now
    other.path.clear();
}

TemporaryFile &TemporaryFile::operator=(TemporaryFile &&other) noexcept
{
    // objects must be different, otherwise the file would be lost
    if (this == &other) {
        return *this;
    }

    // end the own file first, then take over the other one
    this->removeFile();
    this->path = std::move(other.path);
    other.path.clear();

    // the object itself is the result, as after every assignment
    return *this;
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

std::string TemporaryFile::getText() const
{
    // read the only line of the file, without a file the text stays empty
    std::ifstream file(this->path);
    std::string text;
    std::getline(file, text);

    // expose the text
    return text;
}

void TemporaryFile::setText(const std::string &text)
{
    // an object that gave its file away needs a new one
    if (this->path.empty()) {
        this->path = TemporaryFile::getNextPath();
    }

    // opening the file for writing removes the old text
    std::ofstream file(this->path);
    file << text << std::flush;

    // the file must hold the new text
    if (!file) {
        throw std::runtime_error("cannot write " + this->path.string());
    }
}

std::filesystem::path TemporaryFile::getNextPath()
{
    // count this file, the number makes each name different
    ++TemporaryFile::createdCount;

    // the name carries the number
    return "temporary_" + std::to_string(TemporaryFile::createdCount) + ".txt";
}

void TemporaryFile::removeFile() noexcept
{
    // a file that is gone already is no problem here
    std::error_code error;
    std::filesystem::remove(this->path, error);
}

} // namespace copy_and_move::TemporaryFile
