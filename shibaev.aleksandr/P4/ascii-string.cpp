#include "ascii-string.hpp"
#include <algorithm>
#include <limits>
#include <new>
#include <stdexcept>
#include <utility>

namespace shibaev {
  AsciiString::AsciiString() noexcept:
    data_(nullptr),
    size_(0),
    capacity_(0)
  {}

  AsciiString::AsciiString(const AsciiString &other):
    data_(new char[other.size_ + 1]),
    size_(other.size_),
    capacity_(other.size_)
  {
    std::copy_n(other.data(), size_ + 1, data_);
  }

  AsciiString::AsciiString(AsciiString &&other) noexcept:
    data_(other.data_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  AsciiString::~AsciiString()
  {
    delete[] data_;
  }

  AsciiString &AsciiString::operator=(const AsciiString &other)
  {
    AsciiString temp(other);
    std::swap(data_, temp.data_);
    std::swap(size_, temp.size_);
    std::swap(capacity_, temp.capacity_);
    return *this;
  }

  AsciiString &AsciiString::operator=(AsciiString &&other) noexcept
  {
    AsciiString temp(std::move(other));
    std::swap(data_, temp.data_);
    std::swap(size_, temp.size_);
    std::swap(capacity_, temp.capacity_);
    return *this;
  }

  void AsciiString::insert(std::size_t index, char ch)
  {
    if (index > size_) {
      throw std::out_of_range("Index out of range");
    }

    if (size_ == capacity_) {
      grow();
    }
    std::move_backward(data_ + index, data_ + size_ + 1, data_ + size_ + 2);
    data_[index] = ch;
    ++size_;
  }

  void AsciiString::grow()
  {
    const std::size_t max_capacity = std::numeric_limits< std::size_t >::max() - 1;
    if (capacity_ == max_capacity) {
      throw std::bad_alloc{};
    }

    const std::size_t extra = capacity_ == 0 ? 1 : std::min(capacity_, max_capacity - capacity_);
    const std::size_t new_capacity = capacity_ + extra;
    char *const temp = new char[new_capacity + 1];
    std::copy_n(data(), size_ + 1, temp);

    delete[] data_;
    data_ = temp;
    capacity_ = new_capacity;
  }

  void AsciiString::erase(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }

    for (std::size_t i = index; i < size_; ++i) {
      data_[i] = data_[i + 1];
    }
    --size_;
  }

  char &AsciiString::operator[](std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return data_[index];
  }

  const char &AsciiString::operator[](std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return data_[index];
  }

  const char *AsciiString::data() const noexcept
  {
    return data_ ? data_ : "";
  }

  std::size_t AsciiString::size() const noexcept
  {
    return size_;
  }
}
