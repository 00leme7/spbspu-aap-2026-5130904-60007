#include "word-array.hpp"
#include <istream>
#include <utility>

namespace shibaev {
  std::istream &getline(std::istream &input, AsciiString &line)
  {
    const std::istream::sentry guard(input, true);
    if (!guard) {
      return input;
    }

    line = AsciiString{};
    char ch = {};
    while (input.get(ch) && ch != '\n') {
      line.insert(line.size(), ch);
    }

    if (input.eof() && !input.bad() && line.size() != 0) {
      input.clear(input.rdstate() & ~std::ios::failbit);
    }

    return input;
  }

  std::istream &readWords(std::istream &input, std::unique_ptr< AsciiString[] > &words, std::size_t &count,
      bool (*const is_separator)(char))
  {
    const std::istream::sentry guard(input, true);
    if (!guard) {
      return input;
    }

    words.reset();
    count = 0;
    AsciiString word;
    bool has_input = false;
    char ch = {};
    while (input.get(ch) && ch != '\n') {
      has_input = true;
      if (is_separator(ch)) {
        if (word.size() != 0) {
          appendWord(words, count, std::move(word));
        }
      } else {
        word.insert(word.size(), ch);
      }
    }

    if (word.size() != 0) {
      appendWord(words, count, std::move(word));
    }
    if (input.eof() && !input.bad() && has_input) {
      input.clear(input.rdstate() & ~std::ios::failbit);
    }

    return input;
  }
}
