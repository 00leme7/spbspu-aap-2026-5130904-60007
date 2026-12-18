#include <cstddef>
#include <iostream>
#include <istream>
#include <stdexcept>

namespace hounnou {
  class ASCIIString {
  public:
    ASCIIString():
      data_(new char[1]),
      size_(0)
    {
      data_[0] = '\0';
    }

    ASCIIString(const char* str):
      data_(nullptr),
      size_(0)
    {
      while (str[size_] != '\0') {
        ++size_;
      }

      data_ = new char[size_ + 1];

      for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = str[i];
      }

      data_[size_] = '\0';
    }

    ASCIIString(const ASCIIString& other):
      data_(new char[other.size_ + 1]),
      size_(other.size_)
    {
      for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
      }

      data_[size_] = '\0';
    }

    ASCIIString(ASCIIString&& other) noexcept:
      data_(other.data_),
      size_(other.size_)
    {
      other.data_ = nullptr;
      other.size_ = 0;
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

        other.data_ = nullptr;
        other.size_ = 0;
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
    }

    std::size_t size() const noexcept
    {
      return size_;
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

      char* const new_data = new char[size_ + 2];

      for (std::size_t i = 0; i < position; ++i) {
        new_data[i] = data_[i];
      }

      new_data[position] = character;

      for (std::size_t i = position; i < size_; ++i) {
        new_data[i + 1] = data_[i];
      }

      ++size_;
      new_data[size_] = '\0';

      delete[] data_;
      data_ = new_data;
    }

    void insert(std::size_t position, const char* str)
    {
      if (position > size_) {
        throw std::out_of_range("Insert position out of range");
      }

      std::size_t length = 0;
      while (str[length] != '\0') {
        ++length;
      }

      char* const new_data = new char[size_ + length + 1];

      for (std::size_t i = 0; i < position; ++i) {
        new_data[i] = data_[i];
      }

      for (std::size_t i = 0; i < length; ++i) {
        new_data[position + i] = str[i];
      }

      for (std::size_t i = position; i < size_; ++i) {
        new_data[i + length] = data_[i];
      }

      size_ += length;
      new_data[size_] = '\0';

      delete[] data_;
      data_ = new_data;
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
    char* data_;
    std::size_t size_;
  };

  std::istream& getline(std::istream& input, ASCIIString& str)
  {
    str = ASCIIString();

    char character = '\0';

    while (input.get(character)) {
      if (character == '\n') {
        break;
      }

      str.pushBack(character);
    }

    if (input.eof() && !str.empty()) {
      input.clear(input.rdstate() & ~std::ios::failbit);
    }

    return input;
  }

  int hasRepeatingChars(const ASCIIString& str)
  {
    const int MAX_CHARS = 256;
    bool seen[MAX_CHARS] = {false};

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
  hounnou::ASCIIString input;

  if (!hounnou::getline(std::cin, input)) {
    std::cerr << "Input error" << '\n';
    return 1;
  }

  const int result = hounnou::hasRepeatingChars(input);
  std::cout << result << '\n';

  return 0;
}
