#include "matrix.hpp"

#include <algorithm>
#include <limits>

int kugushev::maxDiagonalSum(const int* matrix, std::size_t rows, std::size_t cols)
{
  if (rows == 0 || cols == 0 || (rows == 1 && cols == 1))
  {
    return 0;
  }

  int max_sum = (rows > 1) ? matrix[1 * cols + 0] : matrix[0 * cols + 1];

  for (std::size_t row = 1; row < rows; ++row)
  {
    int current_sum = 0;
    std::size_t r = row;
    std::size_t c = 0;
    while (r < rows && c < cols)
    {
      current_sum += matrix[r * cols + c];
      ++r;
      ++c;
    }
    if (current_sum > max_sum)
    {
      max_sum = current_sum;
    }
  }

  for (std::size_t col = 1; col < cols; ++col)
  {
    int current_sum = 0;
    std::size_t r = 0;
    std::size_t c = col;
    while (r < rows && c < cols)
    {
      current_sum += matrix[r * cols + c];
      ++r;
      ++c;
    }
    if (current_sum > max_sum)
    {
      max_sum = current_sum;
    }
  }

  return max_sum;
}
