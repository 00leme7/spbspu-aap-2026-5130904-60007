#include "ascii-string.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace semenov
{
  AsciiString::AsciiString(const AsciiString& other):
    data_(other.capacity_ ? new char[other.capacity_] : nullptr),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    if (data_)
    {
      std::copy_n(other.data(), size_ + 1, data_.get());
    }
  }

  AsciiString::AsciiString(AsciiString&& other) noexcept
  {
    *this = std::move(other);
  }

  AsciiString& AsciiString::operator=(const AsciiString& other)
  {
    if (this != &other)
    {
      *this = AsciiString(other);
    }
    return *this;
  }

  AsciiString& AsciiString::operator=(AsciiString&& other) noexcept
  {
    if (this != &other)
    {
      data_ = std::move(other.data_);
      size_ = std::exchange(other.size_, 0);
      capacity_ = std::exchange(other.capacity_, 0);
    }
    return *this;
  }

  void AsciiString::insert(std::size_t index, char value)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid string position");
    }
    if (capacity_ == 0 || size_ == capacity_ - 1)
    {
      grow();
    }
    char* const buffer = data_.get();
    std::copy_backward(buffer + index, buffer + size_ + 1, buffer + size_ + 2);
    buffer[index] = value;
    ++size_;
  }

  void AsciiString::erase(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid string position");
    }
    char* const buffer = data_.get();
    std::copy(buffer + index + 1, buffer + size_ + 1, buffer + index);
    --size_;
  }

  char& AsciiString::operator[](std::size_t index) noexcept
  {
    return data_[index];
  }

  const char& AsciiString::operator[](std::size_t index) const noexcept
  {
    return data_[index];
  }

  const char* AsciiString::data() const noexcept
  {
    return data_ ? data_.get() : "";
  }

  const char* AsciiString::cStr() const noexcept
  {
    return data();
  }

  std::size_t AsciiString::size() const noexcept
  {
    return size_;
  }
}
