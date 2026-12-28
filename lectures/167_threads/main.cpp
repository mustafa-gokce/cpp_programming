#include <iostream>
#include <string>
#include <thread>

int main()
{
    // the second thread starts at once and runs the lambda
    std::thread backup([]() {
        // files in the backup
        static constexpr int fileCount = 3;

        // send each line as one text, several pieces could mix with the other thread
        for (int file = 1; file <= fileCount; ++file) {
            std::cout << "backup: file " + std::to_string(file) + '\n';
        }
    });

    // meanwhile the main thread prints the pages of a report
    static constexpr int pageCount = 3;
    for (int page = 1; page <= pageCount; ++page) {
        std::cout << "report: page " + std::to_string(page) + '\n';
    }

    // wait for the second thread, its object must not end while it can be joined
    backup.join();
    std::cout << "both threads are done\n";
}
