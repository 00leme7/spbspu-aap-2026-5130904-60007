#include <cctype>
#include <cstddef>
#include <iostream>
#include <istream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace hounnou {
  class ASCIIString {
  public:
    ASCIIString():
      data_(new char[1]),
      size_(0),
      capacity_(0)
    {
      data_[0] = '\0';
    }

    ASCIIString(const char* str):
      data_(nullptr),
      size_(0),
      capacity_(0)
    {
      while (str[size_] != '\0') {
        ++size_;
      }

      capacity_ = size_;
      data_ = new char[capacity_ + 1];

      for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = str[i];
      }

      data_[size_] = '\0';
    }

    ASCIIString(const ASCIIString& other):
      data_(new char[other.size_ + 1]),
      size_(other.size_),
      capacity_(other.size_)
    {
      for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
      }

      data_[size_] = '\0';
    }

    ASCIIString(ASCIIString&& other) noexcept:
      data_(other.data_),
      size_(other.size_),
      capacity_(other.capacity_)
    {
      other.data_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }

    ~ASCIIString()
    {
      delete[] data_;
    }

    ASCIIString& operator=(const ASCIIString& other)
    {
      if (this != &other) {
        ASCIIString temporary(other);
        swap(temporary);
      }

      return *this;
    }

    ASCIIString& operator=(ASCIIString&& other) noexcept
    {
      if (this != &other) {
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

    void swap(ASCIIString& other) noexcept
    {
      char* const temporary_data = data_;
      data_ = other.data_;
      other.data_ = temporary_data;

      const std::size_t temporary_size = size_;
      size_ = other.size_;
      other.size_ = temporary_size;

      const std::size_t temporary_capacity = capacity_;
      capacity_ = other.capacity_;
      other.capacity_ = temporary_capacity;
    }

    std::size_t size() const noexcept
    {
      return size_;
    }

    std::size_t capacity() const noexcept
    {
      return capacity_;
    }

    bool empty() const noexcept
    {
      return size_ == 0;
    }

    char& operator[](std::size_t index)
    {
      return data_[index];
    }

    const char& operator[](std::size_t index) const
    {
      return data_[index];
    }

    char& at(std::size_t index)
    {
      if (index >= size_) {
        throw std::out_of_range("Index out of range");
      }

      return data_[index];
    }

    const char& at(std::size_t index) const
    {
      if (index >= size_) {
        throw std::out_of_range("Index out of range");
      }

      return data_[index];
    }

    const char* cStr() const noexcept
    {
      return data_ == nullptr ? "" : data_;
    }

    const char* data() const noexcept
    {
      return cStr();
    }

    char* data()
    {
      if (data_ == nullptr) {
        data_ = new char[1];
        data_[0] = '\0';
      }

      return data_;
    }

    void pushBack(char character)
    {
      insert(size_, character);
    }

    void insert(std::size_t position, char character)
    {
      if (position > size_) {
        throw std::out_of_range("Insert position out of range");
      }

      reserve(size_ + 1);

      for (std::size_t i = size_; i > position; --i) {
        data_[i] = data_[i - 1];
      }

      data_[position] = character;
      ++size_;
      data_[size_] = '\0';
    }

    void insert(std::size_t position, const char* str)
    {
      if (position > size_) {
        throw std::out_of_range("Insert position out of range");
      }

      const ASCIIString inserted(str);
      const std::size_t length = inserted.size_;

      reserve(size_ + length);

      for (std::size_t i = size_; i > position; --i) {
        data_[i + length - 1] = data_[i - 1];
      }

      for (std::size_t i = 0; i < length; ++i) {
        data_[position + i] = inserted.data_[i];
      }

      size_ += length;
      data_[size_] = '\0';
    }

    void erase(std::size_t position, std::size_t count = 1)
    {
      if (position > size_) {
        throw std::out_of_range("Erase position out of range");
      }

      if (count > size_ - position) {
        count = size_ - position;
      }

      for (std::size_t i = position; i + count < size_; ++i) {
        data_[i] = data_[i + count];
      }

      size_ -= count;
      data_[size_] = '\0';
    }

  private:
    void reserve(std::size_t required_capacity)
    {
      if (required_capacity <= capacity_) {
        return;
      }

      std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_;

      while (new_capacity < required_capacity) {
        new_capacity += (new_capacity + 1) / 2;
      }

      char* const new_data = new char[new_capacity + 1];

      for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
      }

      new_data[size_] = '\0';

      delete[] data_;
      data_ = new_data;
      capacity_ = new_capacity;
    }

    char* data_;
    std::size_t size_;
    std::size_t capacity_;
  };

  bool isWordSeparator(char character)
  {
    return std::isspace(static_cast< unsigned char >(character)) != 0;
  }

  std::vector< ASCIIString > readWords(std::istream& input, bool (*const is_separator)(char))
  {
    std::vector< ASCIIString > words;
    ASCIIString word;
    char character = '\0';

    while (input.get(character)) {
      if (is_separator(character)) {
        if (!word.empty()) {
          words.push_back(std::move(word));
          word = ASCIIString();
        }
      } else {
        word.pushBack(character);
      }
    }

    if (!word.empty()) {
      words.push_back(std::move(word));
    }

    return words;
  }

  int hasRepeatingChars(const ASCIIString& str)
  {
    const int max_chars = 256;
    bool seen[max_chars] = {false};

    for (std::size_t i = 0; i < str.size(); ++i) {
      const unsigned char character = static_cast< unsigned char >(str[i]);

      if (seen[character]) {
        return 1;
      }

      seen[character] = true;
    }

    return 0;
  }
}

int main()
{
  const std::vector< hounnou::ASCIIString > words = hounnou::readWords(std::cin, hounnou::isWordSeparator);

  if (words.empty()) {
    std::cerr << "Error: no words provided." << '\n';
    return 1;
  }

  for (std::size_t i = 0; i < words.size(); ++i) {
    std::cout << hounnou::hasRepeatingChars(words[i]) << '\n';
  }

  return 0;
}
