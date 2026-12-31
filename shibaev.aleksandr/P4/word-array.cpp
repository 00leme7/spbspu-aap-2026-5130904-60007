#include "word-array.hpp"
#include <utility>

namespace shibaev {
  void appendWord(std::unique_ptr< AsciiString[] > &words, std::size_t &count, AsciiString &&word)
  {
    auto next_words = std::make_unique< AsciiString[] >(count + 1);
    for (std::size_t i = 0; i < count; ++i) {
      next_words[i] = std::move(words[i]);
    }
    next_words[count] = std::move(word);
    words = std::move(next_words);
    ++count;
  }
}
