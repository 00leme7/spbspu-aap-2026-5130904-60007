#include "ascii-string.hpp"

#include <ios>
#include <stdexcept>
#include <utility>

himich::String::String() noexcept:
  data_(nullptr),
  size_(0),
  capacity_(0)
{}

himich::String::String(const char* str):
  data_(nullptr),
  size_(0),
  capacity_(0)
{
  if (str == nullptr) {
    return;
  }
  std::size_t len = 0;
  while (str[len] != '\0') {
    ++len;
  }
  if (len == 0) {
    return;
  }
  data_ = new char[len + 1];
  for (std::size_t i = 0; i <= len; ++i) {
    data_[i] = str[i];
  }
  size_ = len;
  capacity_ = len + 1;
}

himich::String::String(const String& other):
  data_(nullptr),
  size_(0),
  capacity_(0)
{
  if (other.size_ == 0) {
    return;
  }
  data_ = new char[other.size_ + 1];
  for (std::size_t i = 0; i <= other.size_; ++i) {
    data_[i] = other.data_[i];
  }
  size_ = other.size_;
  capacity_ = other.size_ + 1;
}

himich::String::String(String&& other) noexcept:
  data_(other.data_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.data_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

himich::String::~String()
{
  delete[] data_;
}

himich::String& himich::String::operator=(const String& other)
{
  String tmp(other);
  swap(tmp);
  return *this;
}

himich::String& himich::String::operator=(String&& other) noexcept
{
  String tmp(std::move(other));
  swap(tmp);
  return *this;
}

char& himich::String::operator[](std::size_t index) noexcept
{
  return data_[index];
}

const char& himich::String::operator[](std::size_t index) const noexcept
{
  return data_[index];
}

void himich::String::insert(std::size_t pos, char ch)
{
  if (pos > size_) {
    throw std::out_of_range("Insert position is out of range");
  }
  constexpr std::size_t initial_capacity = 16;
  constexpr std::size_t growth_numerator = 3;
  constexpr std::size_t growth_denominator = 2;
  if (size_ + 1 >= capacity_) {
    const std::size_t grown = capacity_ * growth_numerator / growth_denominator;
    reserve((capacity_ == 0) ? initial_capacity : grown);
  }
  for (std::size_t i = size_; i > pos; --i) {
    data_[i] = data_[i - 1];
  }
  data_[pos] = ch;
  ++size_;
  data_[size_] = '\0';
}

void himich::String::erase(std::size_t pos, std::size_t count)
{
  if (pos > size_) {
    throw std::out_of_range("Erase position is out of range");
  }
  if (count > size_ - pos) {
    count = size_ - pos;
  }
  if (count == 0) {
    return;
  }
  for (std::size_t i = pos; i + count <= size_; ++i) {
    data_[i] = data_[i + count];
  }
  size_ -= count;
}

const char* himich::String::cStr() const noexcept
{
  return (data_ == nullptr) ? "" : data_;
}

char* himich::String::data() noexcept
{
  return data_;
}

const char* himich::String::data() const noexcept
{
  return data_;
}

std::size_t himich::String::size() const noexcept
{
  return size_;
}

std::size_t himich::String::capacity() const noexcept
{
  return capacity_;
}

bool himich::String::empty() const noexcept
{
  return size_ == 0;
}

void himich::String::swap(String& other) noexcept
{
  std::swap(data_, other.data_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

void himich::String::reserve(std::size_t new_capacity)
{
  char* const new_data = new char[new_capacity];
  for (std::size_t i = 0; i < size_; ++i) {
    new_data[i] = data_[i];
  }
  new_data[size_] = '\0';
  delete[] data_;
  data_ = new_data;
  capacity_ = new_capacity;
}

std::istream& himich::getWord(std::istream& in, String& str, bool (*is_delimiter)(char))
{
  const std::istream::sentry sentry(in, true);
  if (!sentry) {
    return in;
  }

  char ch = '\0';
  bool found = false;
  while (!found && in.get(ch)) {
    if (ch == '\n') {
      break;
    }
    found = !is_delimiter(ch);
  }
  if (!found) {
    in.setstate(std::ios::failbit);
    return in;
  }

  String tmp;
  tmp.insert(tmp.size(), ch);
  while (in.get(ch)) {
    if (ch == '\n') {
      in.unget();
      break;
    }
    if (is_delimiter(ch)) {
      break;
    }
    tmp.insert(tmp.size(), ch);
  }

  if (in.eof() && !in.bad()) {
    in.clear(std::ios::eofbit);
  }
  str = std::move(tmp);
  return in;
}
