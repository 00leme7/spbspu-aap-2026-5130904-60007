#include "local-minima.hpp"

namespace shibaev {
  const std::size_t border_width = 1;
  const std::size_t min_dimension = 3;
}

std::size_t shibaev::countLocalMinima(const int *const matrix, std::size_t rows, std::size_t columns)
{
  if ((rows < min_dimension) || (columns < min_dimension)) {
    return 0;
  }

  std::size_t count = 0;
  for (std::size_t row = border_width; row < rows - border_width; ++row) {
    for (std::size_t column = border_width; column < columns - border_width; ++column) {
      bool is_minimum = true;
      for (std::size_t i = row - border_width; (i <= row + border_width) && is_minimum; ++i) {
        for (std::size_t j = column - border_width; j <= column + border_width; ++j) {
          if ((i == row) && (j == column)) {
            continue;
          }
          if (matrix[row * columns + column] >= matrix[i * columns + j]) {
            is_minimum = false;
            break;
          }
        }
      }
      if (is_minimum) {
        ++count;
      }
    }
  }
  return count;
}
