#ifndef FREQUENT_TOP_HPP
#define FREQUENT_TOP_HPP

#include <cstddef>

namespace himich {
  constexpr std::size_t alphabet_size = 256;
  constexpr std::size_t top_size = 3;

  char* getFrequentTop(char* dest, const char* src) noexcept;
}

#endif
