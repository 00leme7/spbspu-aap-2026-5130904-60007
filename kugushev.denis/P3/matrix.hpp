#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <cstddef>
#include <iosfwd>

namespace kugushev
{
  bool readMatrix(std::istream& input, int* matrix, std::size_t count);
  int maxDiagonalSum(const int* matrix, std::size_t rows, std::size_t cols);
}

#endif
