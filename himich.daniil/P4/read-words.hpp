#ifndef READ_WORDS_HPP
#define READ_WORDS_HPP

#include <cstddef>
#include <istream>

#include "ascii-string.hpp"

namespace himich {
  String* readWords(std::istream& in, std::size_t& count, bool (*is_delimiter)(char));
}

#endif
