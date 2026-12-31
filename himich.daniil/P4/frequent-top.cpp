#include "frequent-top.hpp"

#include <cctype>

char* himich::getFrequentTop(char* dest, const char* src) noexcept
{
  if (dest == nullptr) {
    return dest;
  }
  if (src == nullptr) {
    dest[0] = '\0';
    return dest;
  }

  std::size_t counts[alphabet_size] = {};
  bool chosen[alphabet_size] = {};

  while (*src != '\0') {
    const unsigned char ch = static_cast< unsigned char >(*src);
    if (!std::isspace(ch)) {
      ++counts[ch];
    }
    ++src;
  }

  for (std::size_t k = 0; k < top_size; ++k) {
    std::size_t max_count = 0;
    std::size_t best = 0;
    for (std::size_t i = 0; i < alphabet_size; ++i) {
      if (counts[i] > max_count) {
        max_count = counts[i];
        best = i;
      }
    }
    if (max_count == 0) {
      break;
    }
    chosen[best] = true;
    counts[best] = 0;
  }

  std::size_t size = 0;
  for (std::size_t i = 0; i < alphabet_size; ++i) {
    if (chosen[i]) {
      dest[size++] = static_cast< char >(i);
    }
  }
  dest[size] = '\0';

  return dest;
}
