#ifndef COUNTER_FILE_COUNTER_FILE_H
#define COUNTER_FILE_COUNTER_FILE_H

#include <fstream>
#include <string>

namespace counter_file::CounterFile {

// a counter that writes to its file
class CounterFile
{
public:
    /*
     * Open the file and start at zero.
     */
    explicit CounterFile(const std::string &path);

    /*
     * The destructor ends the members, so the file is closed.
     * The compiler writes it.
     */
    ~CounterFile() = default;

public:
    // one open file has one owner: no copy
    CounterFile(const CounterFile &other) = delete;
    CounterFile &operator=(const CounterFile &other) = delete;

    // and no move
    CounterFile(CounterFile &&other) = delete;
    CounterFile &operator=(CounterFile &&other) = delete;

public:
    /*
     * Count one more and write the number into the file.
     * Return false when it cannot be written.
     */
    [[nodiscard]] bool add();

    /*
     * Get the number of counts so far.
     */
    [[nodiscard]] int getCount() const;

private:
    std::ofstream file; // the open file
    int count;          // counts so far
};

} // namespace counter_file::CounterFile

#endif // COUNTER_FILE_COUNTER_FILE_H
