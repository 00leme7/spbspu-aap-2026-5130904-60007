#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>

namespace krasilov {
  class AsciiString {
  public:
    AsciiString() noexcept = default;
    AsciiString(const AsciiString& other);
    AsciiString(AsciiString&& other) noexcept;
    AsciiString& operator=(const AsciiString& other);
    AsciiString& operator=(AsciiString&& other) noexcept;
    ~AsciiString();

    void pushBack(char ch);
    void insert(std::size_t pos, char ch);
    void erase(std::size_t pos);
    void clear() noexcept;

    char& operator[](std::size_t index);
    const char& operator[](std::size_t index) const;
    char* data() noexcept;
    const char* data() const noexcept;
    const char* cStr() const noexcept;
    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;

  private:
    void swap(AsciiString& other) noexcept;

    char* buffer_{nullptr};
    std::size_t size_{0};
    std::size_t capacity_{0};
  };
}

#endif
