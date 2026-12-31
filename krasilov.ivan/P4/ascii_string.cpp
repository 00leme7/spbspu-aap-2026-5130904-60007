#include "ascii_string.hpp"
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>
#include <utility>
#include "char_buffer.hpp"

namespace krasilov {
  AsciiString::AsciiString(const AsciiString& other):
    buffer_{new char[other.size_ + 1]},
    size_{other.size_},
    capacity_{other.size_ + 1}
  {
    std::memcpy(buffer_, other.cStr(), capacity_);
  }

  AsciiString::AsciiString(AsciiString&& other) noexcept
  {
    swap(other);
  }

  AsciiString& AsciiString::operator=(const AsciiString& other)
  {
    if (this != &other) {
      AsciiString copy(other);
      swap(copy);
    }
    return *this;
  }

  AsciiString& AsciiString::operator=(AsciiString&& other) noexcept
  {
    if (this != &other) {
      AsciiString moved(std::move(other));
      swap(moved);
    }
    return *this;
  }

  AsciiString::~AsciiString()
  {
    delete[] buffer_;
  }

  void AsciiString::swap(AsciiString& other) noexcept
  {
    std::swap(buffer_, other.buffer_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void AsciiString::pushBack(char ch)
  {
    insert(size_, ch);
  }

  void AsciiString::insert(std::size_t pos, char ch)
  {
    if (pos > size_) {
      throw std::out_of_range("Invalid insertion position");
    }
    if (size_ > std::numeric_limits< std::size_t >::max() - 2) {
      throw std::bad_alloc();
    }
    if (size_ + 2 > capacity_ && !reserveBuffer(buffer_, capacity_, size_, size_ + 2)) {
      throw std::bad_alloc();
    }
    std::memmove(buffer_ + pos + 1, buffer_ + pos, size_ - pos);
    buffer_[pos] = ch;
    buffer_[++size_] = '\0';
  }

  void AsciiString::erase(std::size_t pos)
  {
    if (pos >= size_) {
      throw std::out_of_range("Invalid removal position");
    }
    std::memmove(buffer_ + pos, buffer_ + pos + 1, size_ - pos);
    --size_;
  }

  void AsciiString::clear() noexcept
  {
    size_ = 0;
    if (buffer_) {
      buffer_[0] = '\0';
    }
  }

  char& AsciiString::operator[](std::size_t index)
  {
    return buffer_[index];
  }

  const char& AsciiString::operator[](std::size_t index) const
  {
    return buffer_[index];
  }

  char* AsciiString::data() noexcept
  {
    return buffer_;
  }

  const char* AsciiString::data() const noexcept
  {
    return cStr();
  }

  const char* AsciiString::cStr() const noexcept
  {
    return buffer_ ? buffer_ : "";
  }

  std::size_t AsciiString::size() const noexcept
  {
    return size_;
  }

  std::size_t AsciiString::capacity() const noexcept
  {
    return capacity_ ? capacity_ - 1 : 0;
  }
}
