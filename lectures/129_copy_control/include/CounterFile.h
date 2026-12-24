#ifndef COUNTER_FILE_COUNTER_FILE_H
#define COUNTER_FILE_COUNTER_FILE_H

#include <fstream>
#include <string>

namespace counter_file::CounterFile {

class CounterFile
{
public:
    /*
     * Counter that writes each number to its file.
     * A new counter opens the file and starts at zero.
     * One open file has one owner, so a counter is never copied or moved.
     */
    explicit CounterFile(const std::string &path);

    /*
     * End the members, so the file is closed.
     */
    ~CounterFile();

    // delete copy constructor and copy assignment operator
    CounterFile(const CounterFile &) = delete;
    CounterFile &operator=(const CounterFile &) = delete;

    // delete move constructor and move assignment operator
    CounterFile(CounterFile &&) = delete;
    CounterFile &operator=(CounterFile &&) = delete;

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
    std::ofstream file; // open file with one line for each count
    int count;          // number of counts so far
};

} // namespace counter_file::CounterFile

#endif // COUNTER_FILE_COUNTER_FILE_H
