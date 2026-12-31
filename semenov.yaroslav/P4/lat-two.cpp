#include "lat-two.hpp"
#include <algorithm>
#include <cctype>
#include <cstddef>

namespace semenov
{
  char* collectLetters(const char* const line1, const char* const line2, char* const result) noexcept
  {
    if (line1 == nullptr || line2 == nullptr || result == nullptr)
    {
      return nullptr;
    }
    int amount = 0;
    bool found = false;
    for (std::size_t i = 0; line1[i] != '\0'; ++i)
    {
      const char c = static_cast< char >(std::tolower(static_cast< unsigned char >(line1[i])));
      if (c < 'a' || c > 'z')
      {
        continue;
      }
      found = false;
      for (int x = 0; x < amount; ++x)
      {
        if (result[x] == c)
        {
          found = true;
          break;
        }
      }
      if (!found)
      {
        result[amount++] = c;
      }
    }
    for (std::size_t j = 0; line2[j] != '\0'; ++j)
    {
      const char c = static_cast< char >(std::tolower(static_cast< unsigned char >(line2[j])));
      if (c < 'a' || c > 'z')
      {
        continue;
      }
      found = false;
      for (int x = 0; x < amount; ++x)
      {
        if (result[x] == c)
        {
          found = true;
          break;
        }
      }
      if (!found)
      {
        result[amount++] = c;
      }
    }
    std::sort(result, result + amount);
    result[amount] = '\0';
    return result;
  }
}
