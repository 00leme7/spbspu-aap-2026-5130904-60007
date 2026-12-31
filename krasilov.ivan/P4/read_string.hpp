#ifndef READ_STRING_HPP
#define READ_STRING_HPP

#include <iosfwd>
#include "word_array.hpp"

namespace krasilov {
  using Delimiter = bool (*)(char);

  char* readString(std::istream& in);
  std::istream& readString(std::istream& in, AsciiString& line);
  WordArray readWords(std::istream& in, Delimiter is_delimiter);
}

#endif
