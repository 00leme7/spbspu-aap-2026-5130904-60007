#include "ascii-string.hpp"

#include <algorithm>
#include <limits>
#include <new>
#include <utility>

void semenov::AsciiString::grow()
{
  if (capacity_ > std::numeric_limits< std::size_t >::max() / 2)
  {
    throw std::bad_alloc();
  }
  constexpr std::size_t initial = 8;
  const std::size_t capacity = capacity_ ? capacity_ * 2 : initial;
  std::unique_ptr< char[] > buffer(new char[capacity]);
  std::copy_n(data(), size_ + 1, buffer.get());
  data_ = std::move(buffer);
  capacity_ = capacity;
}
