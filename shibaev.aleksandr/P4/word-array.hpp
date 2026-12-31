#ifndef WORD_ARRAY_HPP
#define WORD_ARRAY_HPP

#include <cstddef>
#include <iosfwd>
#include <memory>
#include "ascii-string.hpp"

namespace shibaev {
  void appendWord(std::unique_ptr< AsciiString[] > &words, std::size_t &count, AsciiString &&word);
  std::istream &readWords(
      std::istream &input, std::unique_ptr< AsciiString[] > &words, std::size_t &count, bool (*is_separator)(char));
}

#endif
