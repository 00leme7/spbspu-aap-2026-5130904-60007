#include "ascii-string.hpp"
#include <cctype>
#include <ios>
#include <stdexcept>
#include <utility>

namespace
{
  std::size_t getCStringLength(const char* str) noexcept
  {
    if (str == nullptr)
    {
      return 0;
    }
    std::size_t length = 0;
    while (str[length] != '\0')
    {
      ++length;
    }
    return length;
  }

  std::size_t calculateNewCapacity(std::size_t current_cap, std::size_t required_cap) noexcept
  {
    constexpr std::size_t initial_capacity = 16;
    constexpr std::size_t growth_den = 2;

    std::size_t new_cap = current_cap < initial_capacity ? initial_capacity : current_cap;
    while (new_cap < required_cap)
    {
      const std::size_t increment = new_cap / growth_den;
      new_cap += increment > 0 ? increment : 1;
    }
    return new_cap;
  }
}

baskakov::AsciiString::AsciiString():
  data_(new char[1]),
  size_(0),
  capacity_(1)
{
  data_[0] = '\0';
}

baskakov::AsciiString::AsciiString(const char* str):
  data_(nullptr),
  size_(getCStringLength(str)),
  capacity_(size_ + 1)
{
  data_ = new char[capacity_];
  for (std::size_t i = 0; i < size_; ++i)
  {
    data_[i] = str[i];
  }
  data_[size_] = '\0';
}

baskakov::AsciiString::AsciiString(const AsciiString& other):
  data_(new char[other.size_ + 1]),
  size_(other.size_),
  capacity_(other.size_ + 1)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    data_[i] = other.data_[i];
  }
  data_[size_] = '\0';
}

baskakov::AsciiString::AsciiString(AsciiString&& other) noexcept:
  data_(other.data_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.data_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

baskakov::AsciiString::~AsciiString()
{
  delete[] data_;
}

baskakov::AsciiString& baskakov::AsciiString::operator=(const AsciiString& other)
{
  if (this != &other)
  {
    AsciiString temp(other);
    swap(temp);
  }
  return *this;
}

baskakov::AsciiString& baskakov::AsciiString::operator=(AsciiString&& other) noexcept
{
  if (this != &other)
  {
    delete[] data_;
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  return *this;
}

std::size_t baskakov::AsciiString::size() const noexcept
{
  return size_;
}

std::size_t baskakov::AsciiString::capacity() const noexcept
{
  return capacity_;
}

bool baskakov::AsciiString::empty() const noexcept
{
  return size_ == 0;
}

void baskakov::AsciiString::reserve(std::size_t new_cap)
{
  if (new_cap <= capacity_)
  {
    return;
  }
  char* const new_data = new char[new_cap];
  for (std::size_t i = 0; i < size_; ++i)
  {
    new_data[i] = data_[i];
  }
  new_data[size_] = '\0';
  delete[] data_;
  data_ = new_data;
  capacity_ = new_cap;
}

void baskakov::AsciiString::clear() noexcept
{
  size_ = 0;
  if (data_ != nullptr)
  {
    data_[0] = '\0';
  }
}

void baskakov::AsciiString::insert(std::size_t pos, char ch)
{
  if (pos > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  const std::size_t required = size_ + 1 + 1;
  if (required > capacity_)
  {
    reserve(calculateNewCapacity(capacity_, required));
  }
  for (std::size_t i = size_; i > pos; --i)
  {
    data_[i] = data_[i - 1];
  }
  data_[pos] = ch;
  ++size_;
  data_[size_] = '\0';
}

void baskakov::AsciiString::insert(std::size_t pos, const char* str)
{
  if (pos > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  const std::size_t add_len = getCStringLength(str);
  if (add_len == 0)
  {
    return;
  }
  const std::size_t required = size_ + add_len + 1;
  if (required > capacity_)
  {
    reserve(calculateNewCapacity(capacity_, required));
  }
  for (std::size_t i = size_; i > pos; --i)
  {
    data_[i + add_len - 1] = data_[i - 1];
  }
  for (std::size_t i = 0; i < add_len; ++i)
  {
    data_[pos + i] = str[i];
  }
  size_ += add_len;
  data_[size_] = '\0';
}

void baskakov::AsciiString::pushBack(char ch)
{
  insert(size_, ch);
}

void baskakov::AsciiString::erase(std::size_t pos, std::size_t count)
{
  if (pos >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  const std::size_t max_count = size_ - pos;
  const std::size_t actual_count = count > max_count ? max_count : count;
  for (std::size_t i = pos; (i + actual_count) < size_; ++i)
  {
    data_[i] = data_[i + actual_count];
  }
  size_ -= actual_count;
  data_[size_] = '\0';
}

char& baskakov::AsciiString::operator[](std::size_t index) noexcept
{
  return const_cast< char& >(static_cast< const AsciiString& >(*this)[index]);
}

const char& baskakov::AsciiString::operator[](std::size_t index) const noexcept
{
  return data_[index];
}

char& baskakov::AsciiString::at(std::size_t index)
{
  return const_cast< char& >(static_cast< const AsciiString& >(*this).at(index));
}

const char& baskakov::AsciiString::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return data_[index];
}

const char* baskakov::AsciiString::cStr() const noexcept
{
  return data_ != nullptr ? data_ : "";
}

const char* baskakov::AsciiString::data() const noexcept
{
  return data_ != nullptr ? data_ : "";
}

void baskakov::AsciiString::swap(AsciiString& other) noexcept
{
  std::swap(data_, other.data_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

bool baskakov::isWhitespace(char ch) noexcept
{
  return std::isspace(static_cast< unsigned char >(ch)) != 0;
}

std::istream& baskakov::readLine(std::istream& in, AsciiString& str, bool (*is_delimiter)(char))
{
  str.clear();
  if (is_delimiter == nullptr)
  {
    throw std::invalid_argument("Null delimiter predicate");
  }

  const std::istream::sentry guard(in, true);
  if (!guard)
  {
    return in;
  }

  std::size_t extracted = 0;
  char ch = '\0';
  while (in.get(ch))
  {
    ++extracted;
    if (is_delimiter(ch))
    {
      break;
    }
    str.pushBack(ch);
  }

  if (extracted == 0)
  {
    in.setstate(std::ios::failbit);
  }
  else if (in.eof() && !in.bad())
  {
    in.clear(in.rdstate() & ~std::ios::failbit);
  }
  return in;
}

std::istream& baskakov::readLine(std::istream& in, AsciiString& str, char delim)
{
  str.clear();
  const std::istream::sentry guard(in, true);
  if (!guard)
  {
    return in;
  }

  std::size_t extracted = 0;
  char ch = '\0';
  while (in.get(ch))
  {
    ++extracted;
    if (ch == delim)
    {
      break;
    }
    str.pushBack(ch);
  }

  if (extracted == 0)
  {
    in.setstate(std::ios::failbit);
  }
  else if (in.eof() && !in.bad())
  {
    in.clear(in.rdstate() & ~std::ios::failbit);
  }
  return in;
}

std::istream& baskakov::readLine(std::istream& in, AsciiString& str)
{
  return readLine(in, str, '\n');
}

char* baskakov::readLine(std::istream& in)
{
  AsciiString temp;
  readLine(in, temp);
  const std::size_t len = temp.size();
  char* const buffer = new char[len + 1];
  const char* const src = temp.cStr();
  for (std::size_t i = 0; i <= len; ++i)
  {
    buffer[i] = src[i];
  }
  return buffer;
}

baskakov::AsciiString* baskakov::readWords(std::istream& in, std::size_t& count, bool (*is_delimiter)(char))
{
  count = 0;
  if (is_delimiter == nullptr)
  {
    throw std::invalid_argument("Null delimiter predicate");
  }

  AsciiString* words = nullptr;
  AsciiString word;
  try
  {
    while (readLine(in, word, is_delimiter))
    {
      if (!word.empty())
      {
        AsciiString* const new_words = new AsciiString[count + 1];
        for (std::size_t i = 0; i < count; ++i)
        {
          new_words[i] = std::move(words[i]);
        }
        new_words[count] = std::move(word);
        delete[] words;
        words = new_words;
        ++count;
      }
    }
  }
  catch (...)
  {
    delete[] words;
    count = 0;
    throw;
  }

  return words;
}
