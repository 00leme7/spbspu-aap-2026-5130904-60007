#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>
#include <iosfwd>

namespace shibaev {
  class AsciiString {
  public:
    AsciiString() noexcept;
    AsciiString(const AsciiString &other);
    AsciiString(AsciiString &&other) noexcept;
    ~AsciiString();
    AsciiString &operator=(const AsciiString &other);
    AsciiString &operator=(AsciiString &&other) noexcept;

    void insert(std::size_t index, char ch);
    void erase(std::size_t index);
    char &operator[](std::size_t index);
    const char &operator[](std::size_t index) const;
    const char *data() const noexcept;
    std::size_t size() const noexcept;

  private:
    void grow();
    char *data_;
    std::size_t size_;
    std::size_t capacity_;
  };

  std::istream &getline(std::istream &input, AsciiString &line);
}

#endif
