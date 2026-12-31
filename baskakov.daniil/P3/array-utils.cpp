#include "array-utils.hpp"

bool baskakov::readArray(std::istream& in, int* array, int size)
{
  if ((array == nullptr) && (size > 0)) {
    return false;
  }
  for (int i = 0; i < size; ++i) {
    if (!(in >> array[i])) {
      return false;
    }
  }
  return true;
}

bool baskakov::isMinInArray(const int* array, int size, int stride, int value) noexcept
{
  if ((array == nullptr) || (size <= 0)) {
    return true;
  }
  for (int i = 0; i < size; ++i) {
    if (array[i * stride] < value) {
      return false;
    }
  }
  return true;
}

bool baskakov::isMaxInArray(const int* array, int size, int stride, int value) noexcept
{
  if ((array == nullptr) || (size <= 0)) {
    return true;
  }
  for (int i = 0; i < size; ++i) {
    if (array[i * stride] > value) {
      return false;
    }
  }
  return true;
}
