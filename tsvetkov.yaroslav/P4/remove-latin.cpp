#include "remove-latin.hpp"
#include <cctype>
#include <cstddef>

char* tsvetkov::removeLatin(const char* src, char* dst) noexcept
{
  if (src == nullptr || dst == nullptr)
  {
    return nullptr;
  }
  std::size_t j = 0;
  for (std::size_t i = 0; src[i] != '\0'; i++)
  {
    const unsigned char ch = src[i];
    if (!std::isalpha(ch))
    {
      dst[j] = src[i];
      j++;
    }
  }
  dst[j] = '\0';
  return dst;
}
