#include "matrix.hpp"

#include <istream>

bool kugushev::readMatrix(std::istream& input, int* matrix, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    if (!(input >> matrix[i]))
    {
      return false;
    }
  }
  return true;
}
