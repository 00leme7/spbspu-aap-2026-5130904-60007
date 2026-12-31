#include "expand.hpp"

char* sapozhkov::expand(const char* str, size_t size, size_t capacity)
{
  char* const bigger = new char[capacity];
  for (size_t i = 0; i < size; ++i)
  {
    bigger[i] = str[i];
  }
  return bigger;
}
