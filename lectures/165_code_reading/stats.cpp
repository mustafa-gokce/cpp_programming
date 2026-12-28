#include "stats.h"

#include <cctype>
#include <fstream>
#include <stdexcept>

std::string word_stats::clean(const std::string_view word) {
  std::string key;
  for (const char letter : word) {
    const auto code = static_cast<unsigned char>(letter);
    if (std::isalpha(code)) key += static_cast<char>(std::tolower(code));
  }
  return key;
}

void word_stats::add(std::istream &in, const std::size_t min_length) {
  std::string word;
  while (in >> word) {
    // a dash alone has no letters, so this round of the loop ends early
    const auto key = clean(word);
    if (key.empty()) { continue; }

    // leave out a word that is too short
    if (key.size() < min_length) { continue; }

    counts_[key]++;
    total_++;
  }
}

int word_stats::count(const std::string_view word) const {
  const auto found = counts_.find(clean(word));
  return found == counts_.end() ? 0 : found->second;
}

word_stats read_file(const std::string &path) {
  std::ifstream file(path);
  if (!file) throw std::runtime_error("cannot open " + path);

  // fill the result
  word_stats stats;
  stats.add(file);

  return stats;
}
