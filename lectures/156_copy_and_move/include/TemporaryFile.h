#ifndef COPY_AND_MOVE_TEMPORARY_FILE_H
#define COPY_AND_MOVE_TEMPORARY_FILE_H

#include <filesystem>
#include <string>

namespace copy_and_move::TemporaryFile {

class TemporaryFile final
{
public:
    /*
     * File with one line of text, removed when its object ends.
     * A file that cannot be written throws std::runtime_error.
     */
    explicit TemporaryFile(const std::string &text);

    /*
     * Remove the file.
     */
    ~TemporaryFile();

    /*
     * Create a copy with a new file that holds the same text.
     */
    TemporaryFile(const TemporaryFile &other);

    /*
     * Take over the text of the other object, this object keeps its own file.
     */
    TemporaryFile &operator=(const TemporaryFile &other);

    /*
     * Take over the file of the other object, which has no file afterwards.
     * It promises that no exception leaves it.
     */
    TemporaryFile(TemporaryFile &&other) noexcept;

    /*
     * Remove the own file and take over the file of the other object.
     */
    TemporaryFile &operator=(TemporaryFile &&other) noexcept;

public:
    /*
     * Get the number of files that all objects together have created.
     */
    [[nodiscard]] static int getCreatedCount();

    /*
     * Get the path of the file, it is empty after a move.
     */
    [[nodiscard]] std::string getPath() const;

    /*
     * Get the text of the file, it is empty after a move.
     */
    [[nodiscard]] std::string getText() const;

    /*
     * Replace the text of the file.
     * An object without a file gets a new one.
     * A file that cannot be written throws std::runtime_error.
     */
    void setText(const std::string &text);

private:
    /*
     * Get the path for one more file, which counts from now on.
     */
    [[nodiscard]] static std::filesystem::path getNextPath();

    /*
     * Remove the file, if there is one.
     */
    void removeFile() noexcept;

private:
    static int createdCount;    // files that all objects have created
    std::filesystem::path path; // path of the file, empty after a move
};

} // namespace copy_and_move::TemporaryFile

#endif // COPY_AND_MOVE_TEMPORARY_FILE_H
