#ifndef READ_LINE_HPP
#define READ_LINE_HPP

#include <cstddef>
#include <istream>
#include "string.hpp"

namespace tsvetkov
{
  std::istream& getline(std::istream& in, String& str);
  String* readWords(std::istream& in, std::size_t& n, int (*sep)(int));
}

#endif
