#include "string.hpp"
#include <cstring>
#include <stdexcept>
#include <utility>

tsvetkov::String::String():
  data_(new char[1]),
  size_(0),
  cap_(1)
{
  data_[0] = '\0';
}

tsvetkov::String::String(std::size_t n, char c):
  data_(new char[n + 1]),
  size_(n),
  cap_(n + 1)
{
  for (std::size_t i = 0; i < n; ++i)
  {
    data_[i] = c;
  }
  data_[size_] = '\0';
}

tsvetkov::String::String(const String& other):
  data_(new char[other.size_ + 1]),
  size_(other.size_),
  cap_(other.size_ + 1)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    data_[i] = other.data_[i];
  }
  data_[size_] = '\0';
}

tsvetkov::String::String(String&& other) noexcept:
  data_(other.data_),
  size_(other.size_),
  cap_(other.cap_)
{
  other.data_ = nullptr;
  other.size_ = 0;
  other.cap_ = 0;
}

tsvetkov::String& tsvetkov::String::operator=(const String& other)
{
  if (this != &other)
  {
    String copy(other);
    *this = std::move(copy);
  }
  return *this;
}

tsvetkov::String& tsvetkov::String::operator=(String&& other) noexcept
{
  if (this != &other)
  {
    delete[] data_;
    data_ = other.data_;
    size_ = other.size_;
    cap_ = other.cap_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.cap_ = 0;
  }
  return *this;
}

tsvetkov::String::~String()
{
  delete[] data_;
}

void tsvetkov::String::reserve(std::size_t cap)
{
  if (cap <= cap_)
  {
    return;
  }
  char* const buf = new char[cap];
  for (std::size_t i = 0; i < size_; ++i)
  {
    buf[i] = data_[i];
  }
  buf[size_] = '\0';
  delete[] data_;
  data_ = buf;
  cap_ = cap;
}

std::size_t tsvetkov::String::capacity() const noexcept
{
  return cap_;
}

void tsvetkov::String::insert(std::size_t pos, const char* str)
{
  if (pos > size_)
  {
    throw std::out_of_range("Позиция за пределами строки");
  }
  const std::size_t n = std::strlen(str);
  if (size_ + n + 1 > cap_)
  {
    std::size_t cap = cap_ + cap_ / 2 + 1;
    if (cap < size_ + n + 1)
    {
      cap = size_ + n + 1;
    }
    reserve(cap);
  }
  for (std::size_t i = size_; i > pos; --i)
  {
    data_[i - 1 + n] = data_[i - 1];
  }
  for (std::size_t i = 0; i < n; ++i)
  {
    data_[pos + i] = str[i];
  }
  size_ += n;
  data_[size_] = '\0';
}

void tsvetkov::String::insert(std::size_t pos, char c)
{
  const char str[2] = {c, '\0'};
  insert(pos, str);
}

void tsvetkov::String::erase(std::size_t pos, std::size_t n)
{
  if (pos > size_)
  {
    throw std::out_of_range("Позиция за пределами строки");
  }
  if (n > size_ - pos)
  {
    n = size_ - pos;
  }
  for (std::size_t i = pos; i + n < size_; ++i)
  {
    data_[i] = data_[i + n];
  }
  size_ -= n;
  if (data_ != nullptr)
  {
    data_[size_] = '\0';
  }
}

void tsvetkov::String::pushBack(char c)
{
  insert(size_, c);
}

void tsvetkov::String::clear() noexcept
{
  size_ = 0;
  if (data_ != nullptr)
  {
    data_[0] = '\0';
  }
}

char& tsvetkov::String::operator[](std::size_t i)
{
  return data_[i];
}

const char& tsvetkov::String::operator[](std::size_t i) const
{
  return data_[i];
}

std::size_t tsvetkov::String::size() const noexcept
{
  return size_;
}

bool tsvetkov::String::empty() const noexcept
{
  return size_ == 0;
}

const char* tsvetkov::String::cStr() const noexcept
{
  return data_ != nullptr ? data_ : "";
}

char* tsvetkov::String::data() noexcept
{
  return data_;
}

const char* tsvetkov::String::data() const noexcept
{
  return data_;
}
