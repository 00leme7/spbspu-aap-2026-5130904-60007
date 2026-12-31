#include "matrix.hpp"
#include <fstream>
#include <iostream>

namespace krasilov {

  bool readElements(std::istream & in, Elem * const data, const std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i) {
      Elem value = 0;
      if (!(in >> value)) {
        return false;
      }
      data[i] = value;
    }

    in >> std::ws;
    return in.eof();
  }

  void print(std::ostream & out, const Elem * const matrix, const std::size_t rows, const std::size_t cols)
  {
    out << rows << ' ' << cols;
    for (std::size_t i = 0; i < rows; ++i) {
      for (std::size_t j = 0; j < cols; ++j) {
        out << ' ' << matrix[i * cols + j];
      }
    }
    out << '\n';
  }

  int process(std::istream & in, const char * const out_name, Elem * const data, const std::size_t rows,
      const std::size_t cols, const MatrixTransform transform)
  {
    if (!readElements(in, data, rows * cols)) {
      std::cerr << "Incorrect matrix" << '\n';
      return ERROR_BAD_DATA;
    }

    if (!transform(data, rows, cols)) {
      std::cerr << "Matrix value overflow" << '\n';
      return ERROR_BAD_DATA;
    }

    std::ofstream out(out_name);
    if (!out) {
      std::cerr << "Cannot open output file" << '\n';
      return ERROR_BAD_DATA;
    }

    print(out, data, rows, cols);
    if (!out) {
      std::cerr << "Cannot write output file" << '\n';
      return ERROR_BAD_DATA;
    }

    return 0;
  }

}
