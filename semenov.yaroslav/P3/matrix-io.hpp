#ifndef MATRIX_IO_HPP
#define MATRIX_IO_HPP

#include <iosfwd>
#include <cstddef>

namespace semenov
{
  bool readMatrix(std::istream& input, int* arr, std::size_t count);
  void writeMatrix(std::ostream& output, const int* arr, int rows, int cols);
}

#endif
