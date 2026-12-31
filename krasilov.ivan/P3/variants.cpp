#include "variants.hpp"

#include <limits>

namespace krasilov {

  namespace {

    bool addIncrement(Elem & value, const Elem amount, const Elem max_value)
    {
      if (value > max_value - amount) {
        return false;
      }
      value += amount;
      return true;
    }

  }

  bool transform(Elem * const matrix, const std::size_t rows, const std::size_t cols)
  {
    if (rows == 0 || cols == 0) {
      return true;
    }

    long long top = 0;
    long long bottom = static_cast< long long >(rows) - 1;
    long long left = 0;
    long long right = static_cast< long long >(cols) - 1;
    Elem increment = 1;
    const Elem max_value = std::numeric_limits< Elem >::max();

    while (top <= bottom && left <= right) {
      for (long long i = top; i <= bottom; ++i) {
        const std::size_t index = static_cast< std::size_t >(i) * cols + static_cast< std::size_t >(left);
        if (!addIncrement(matrix[index], increment, max_value)) {
          return false;
        }
        ++increment;
      }
      ++left;
      if (left > right) {
        break;
      }

      for (long long j = left; j <= right; ++j) {
        const std::size_t index = static_cast< std::size_t >(bottom) * cols + static_cast< std::size_t >(j);
        if (!addIncrement(matrix[index], increment, max_value)) {
          return false;
        }
        ++increment;
      }
      --bottom;
      if (top > bottom) {
        break;
      }

      for (long long i = bottom; i >= top; --i) {
        const std::size_t index = static_cast< std::size_t >(i) * cols + static_cast< std::size_t >(right);
        if (!addIncrement(matrix[index], increment, max_value)) {
          return false;
        }
        ++increment;
      }
      --right;
      if (left > right) {
        break;
      }

      for (long long j = right; j >= left; --j) {
        const std::size_t index = static_cast< std::size_t >(top) * cols + static_cast< std::size_t >(j);
        if (!addIncrement(matrix[index], increment, max_value)) {
          return false;
        }
        ++increment;
      }
      ++top;
    }

    return true;
  }

}
