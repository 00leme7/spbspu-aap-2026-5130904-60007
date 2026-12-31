#include "matrix.hpp"
#include "variants.hpp"
#include <fstream>
#include <iostream>
#include <limits>
#include <new>

namespace krasilov {

  int parseMode(const char * const value)
  {
    if ((value[0] == '1' || value[0] == '2') && value[1] == '\0') {
      return value[0] - '0';
    }
    return 0;
  }

}

int main(const int argc, char * argv[])
{
  if (argc != 4) {
    std::cerr << "Usage: ./lab num input output" << '\n';
    return krasilov::ERROR_BAD_ARGS;
  }

  const int mode = krasilov::parseMode(argv[1]);
  if (mode == 0) {
    std::cerr << "First parameter must be 1 or 2" << '\n';
    return krasilov::ERROR_BAD_ARGS;
  }

  std::ifstream in(argv[2]);
  if (!in) {
    std::cerr << "Cannot open input file" << '\n';
    return krasilov::ERROR_BAD_DATA;
  }

  int row_count = 0;
  int column_count = 0;
  if (!(in >> row_count >> column_count) || row_count < 0 || column_count < 0) {
    std::cerr << "Incorrect matrix" << '\n';
    return krasilov::ERROR_BAD_DATA;
  }

  const std::size_t rows = static_cast< std::size_t >(row_count);
  const std::size_t cols = static_cast< std::size_t >(column_count);
  const std::size_t size_max = std::numeric_limits< std::size_t >::max();

  if (cols != 0 && rows > size_max / cols) {
    std::cerr << "Matrix is too large" << '\n';
    return krasilov::ERROR_BAD_DATA;
  }

  const std::size_t total = rows * cols;
  if (total > size_max / sizeof(krasilov::Elem)) {
    std::cerr << "Matrix is too large" << '\n';
    return krasilov::ERROR_BAD_DATA;
  }

  if (mode == 1) {
    if (total > krasilov::FIXED_CAPACITY) {
      std::cerr << "Matrix is too large" << '\n';
      return krasilov::ERROR_BAD_DATA;
    }

    krasilov::Elem data[krasilov::FIXED_CAPACITY] = {};
    return krasilov::process(in, argv[3], data, rows, cols, krasilov::transform);
  }

  krasilov::Elem * data = nullptr;
  if (total != 0) {
    data = new (std::nothrow) krasilov::Elem[total];
    if (data == nullptr) {
      std::cerr << "Not enough memory" << '\n';
      return krasilov::ERROR_BAD_DATA;
    }
  }

  const int result = krasilov::process(in, argv[3], data, rows, cols, krasilov::transform);
  delete[] data;
  return result;
}
