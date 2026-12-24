#include <fstream>
#include <iostream>
#include <string>

int main()
{
    // file must be open, app adds to its end
    const std::string fileName = "events.txt";
    std::ofstream file(fileName, std::ios::app);
    if (!file) {
        std::cerr << "Cannot open " << fileName << '\n';
        return 1;
    }

    // one event in each line
    file << "server started\n";
    file << "user maria logged in\n";
    file << "backup finished\n";

    // every line must be in the file, close writes the rest
    file.close();
    if (!file) {
        std::cerr << "Cannot write " << fileName << '\n';
        return 1;
    }
}
