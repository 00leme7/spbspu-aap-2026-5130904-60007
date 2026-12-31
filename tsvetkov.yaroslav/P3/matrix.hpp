#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <istream>
#include <ostream>

namespace tsvetkov
{
  bool readMatrix(std::istream& in, int* matrix, int rows, int cols);
  void writeMatrix(std::ostream& out, const int* matrix, int rows, int cols);
}

#endif
