#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <cstddef>
#include <iosfwd>

namespace krasilov {

  using Elem = long long;
  using MatrixTransform = bool (*)(Elem *, std::size_t, std::size_t);

  constexpr int ERROR_BAD_ARGS = 1;
  constexpr int ERROR_BAD_DATA = 2;
  constexpr std::size_t FIXED_CAPACITY = 10000;

  bool readElements(std::istream &in, Elem *data, std::size_t count);
  void print(std::ostream &out, const Elem *matrix, std::size_t rows, std::size_t cols);
  int process(std::istream &in, const char *out_name, Elem *data, std::size_t rows, std::size_t cols,
      MatrixTransform transform);

}

#endif
