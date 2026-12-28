#include <iostream>
#include <stdexcept>

#include "stats.h"

using namespace std;

int main(int argc, char *argv[]) {
  if (argc != 2) {
    cerr << "usage: word_stats FILE\n";
    return 1;
  }

  // a file that cannot be opened ends up in catch
  try {
    const auto stats = read_file(argv[1]);
    const auto &words = stats.words();
    cout << stats.count() << " words, " << words.size() << " different\n";
    cout << "sensor: " << stats.count("Sensor") << "\n";  // text.txt is about a sensor
    cout << "highest count: " << max_count(words) << "\n";
  } catch (const runtime_error &error) {
    cerr << error.what() << "\n";
    return 1;
  }
}
