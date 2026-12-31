#ifndef ARRAY_UTILS_HPP
#define ARRAY_UTILS_HPP

#include <istream>

namespace baskakov {
  bool readArray(std::istream& in, int* array, int size);
  bool isMinInArray(const int* array, int size, int stride, int value) noexcept;
  bool isMaxInArray(const int* array, int size, int stride, int value) noexcept;
}

#endif
