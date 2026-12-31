#include "array-expansion.hpp"
#include <utility>

tsvetkov::String* tsvetkov::expand(String* words, std::size_t n)
{
  String* const buf = new String[n + 1];
  for (std::size_t i = 0; i < n; i++)
  {
    buf[i] = std::move(words[i]);
  }
  delete[] words;
  return buf;
}
