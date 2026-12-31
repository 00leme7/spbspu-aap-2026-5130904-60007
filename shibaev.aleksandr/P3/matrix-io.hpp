#ifndef MATRIX_IO_HPP
#define MATRIX_IO_HPP

#include <cstddef>
#include <iosfwd>

namespace shibaev {
  const char *readDimensions(std::istream &file, std::size_t &rows, std::size_t &columns);
  const char *readMatrix(std::istream &file, int *matrix, std::size_t total);
}

#endif
