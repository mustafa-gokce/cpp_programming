#include <fstream>
#include <iostream>
#include <string>

int main()
{
    // the file is made if it is not there
    const std::string fileName = "events.txt";
    std::ofstream file(fileName);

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
