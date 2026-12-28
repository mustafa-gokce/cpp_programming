#pragma once

#include <algorithm>
#include <istream>
#include <map>
#include <string>
#include <string_view>

using word_map = std::map<std::string, int>;

// the highest count in a map, whatever the type of its keys
template <typename Key>
int max_count(const std::map<Key, int> &counts) {
  const auto best = std::max_element(counts.cbegin(), counts.cend(),
      [](const auto &left, const auto &right) { return left.second < right.second; });

  // an empty map has no highest count
  return best == counts.cend() ? 0 : best->second;
}

class word_stats {
 public:
  // count the words of a stream that have at least min_length letters
  void add(std::istream &in, std::size_t min_length = 1);

  // expose the number of words
  int count() const { return total_; }

  // how often one word was found
  int count(std::string_view word) const;

  // expose the words with their counts
  const word_map &words() const { return counts_; }

  // lower case letters only, no object is needed
  static std::string clean(std::string_view word);

 private:
  word_map counts_;
  int total_ = 0;
};

// count the words of a file, throws when it cannot be opened
word_stats read_file(const std::string &path);
