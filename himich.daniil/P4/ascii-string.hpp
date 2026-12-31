#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>
#include <istream>

namespace himich {
  class String {
  public:
    String() noexcept;
    String(const char* str);
    String(const String& other);
    String(String&& other) noexcept;
    ~String();

    String& operator=(const String& other);
    String& operator=(String&& other) noexcept;

    char& operator[](std::size_t index) noexcept;
    const char& operator[](std::size_t index) const noexcept;

    void insert(std::size_t pos, char ch);
    void erase(std::size_t pos, std::size_t count = 1);

    const char* cStr() const noexcept;
    char* data() noexcept;
    const char* data() const noexcept;

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;
    void swap(String& other) noexcept;

  private:
    char* data_;
    std::size_t size_;
    std::size_t capacity_;

    void reserve(std::size_t new_capacity);
  };

  std::istream& getWord(std::istream& in, String& str, bool (*is_delimiter)(char));
}

#endif
