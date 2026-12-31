#include "has-same.hpp"
#include <cstddef>

int sapozhkov::hasSame(const char* a, const char* b)
{
  if (a == nullptr || b == nullptr)
  {
    return 0;
  }
  for (size_t i = 0; a[i] != '\0'; ++i)
  {
    for (size_t j = 0; b[j] != '\0'; ++j)
    {
      if (a[i] == b[j])
      {
        return 1;
      }
    }
  }
  return 0;
}
