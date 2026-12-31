#ifndef READ_LINE_HPP
#define READ_LINE_HPP
#include <cstddef>
#include <istream>

namespace sapozhkov
{
  char* readLine(std::istream& in, size_t& size);
}

#endif
