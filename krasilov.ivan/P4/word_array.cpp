#include "word_array.hpp"
#include <limits>
#include <new>
#include <utility>

namespace krasilov {
  void WordArray::append(AsciiString&& word)
  {
    if (size_ == capacity_) {
      if (capacity_ > std::numeric_limits< std::size_t >::max() / 2) {
        throw std::bad_alloc();
      }
      const std::size_t next = capacity_ ? capacity_ * 2 : 1;
      auto expanded = std::make_unique< AsciiString[] >(next);
      for (std::size_t i{0}; i < size_; ++i) {
        expanded[i] = std::move(words_[i]);
      }
      words_ = std::move(expanded);
      capacity_ = next;
    }
    words_[size_] = std::move(word);
    ++size_;
  }

  std::size_t WordArray::size() const noexcept
  {
    return size_;
  }

  const AsciiString& WordArray::operator[](std::size_t index) const
  {
    return words_[index];
  }
}
