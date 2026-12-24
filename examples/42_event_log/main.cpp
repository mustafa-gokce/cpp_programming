#include <fstream>
#include <iostream>
#include <string>

int main()
{
    // app adds to the end of the file
    const std::string fileName = "events.txt";
    std::ofstream file(fileName, std::ios::app);

    // stop if the file is not open
    if (!file) {
        std::cerr << "Cannot open " << fileName << '\n';
        return 1;
    }

    // one event in each line
    file << "server started\n";
    file << "user maria logged in\n";
    file << "backup finished\n";
}
