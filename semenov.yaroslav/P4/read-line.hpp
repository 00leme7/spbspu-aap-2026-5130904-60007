#ifndef READ_LINE_HPP
#define READ_LINE_HPP

#include "ascii-string.hpp"
#include <iosfwd>

namespace semenov
{
  std::istream& readLine(std::istream& input, AsciiString& line);
  std::istream& readLine(
      std::istream& input, std::unique_ptr< AsciiString[] >& words, std::size_t& count, int (*is_separator)(int));
}

#endif
