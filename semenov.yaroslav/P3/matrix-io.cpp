#include "matrix-io.hpp"
#include <istream>
#include <ostream>

bool semenov::readMatrix(std::istream& input, int* const arr, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    if (!(input >> arr[i]))
    {
      return false;
    }
  }
  return true;
}

void semenov::writeMatrix(std::ostream& output, const int* const arr, int rows, int cols)
{
  output << rows << ' ' << cols;
  const std::size_t count = static_cast< std::size_t >(rows) * cols;
  for (std::size_t i = 0; i < count; ++i)
  {
    output << ' ' << arr[i];
  }
}
