#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>
#include <memory>

namespace semenov
{
  class AsciiString
  {
  public:
    AsciiString() noexcept = default;
    AsciiString(const AsciiString& other);
    AsciiString(AsciiString&& other) noexcept;
    AsciiString& operator=(const AsciiString& other);
    AsciiString& operator=(AsciiString&& other) noexcept;

    void insert(std::size_t index, char value);
    void erase(std::size_t index);
    char& operator[](std::size_t index) noexcept;
    const char& operator[](std::size_t index) const noexcept;
    const char* data() const noexcept;
    const char* cStr() const noexcept;
    std::size_t size() const noexcept;

  private:
    std::unique_ptr< char[] > data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void grow();
  };
}

#endif
