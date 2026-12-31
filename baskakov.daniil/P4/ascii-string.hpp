#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>
#include <istream>

namespace baskakov
{
  class AsciiString
  {
  public:
    AsciiString();
    AsciiString(const char* str);
    AsciiString(const AsciiString& other);
    AsciiString(AsciiString&& other) noexcept;
    ~AsciiString();

    AsciiString& operator=(const AsciiString& other);
    AsciiString& operator=(AsciiString&& other) noexcept;

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;

    void reserve(std::size_t new_cap);
    void clear() noexcept;

    void insert(std::size_t pos, char ch);
    void insert(std::size_t pos, const char* str);
    void pushBack(char ch);
    void erase(std::size_t pos, std::size_t count = 1);

    char& operator[](std::size_t index) noexcept;
    const char& operator[](std::size_t index) const noexcept;
    char& at(std::size_t index);
    const char& at(std::size_t index) const;

    const char* cStr() const noexcept;
    const char* data() const noexcept;

    void swap(AsciiString& other) noexcept;

  private:
    char* data_;
    std::size_t size_;
    std::size_t capacity_;
  };

  bool isWhitespace(char ch) noexcept;

  std::istream& readLine(std::istream& in, AsciiString& str, char delim);
  std::istream& readLine(std::istream& in, AsciiString& str);
  std::istream& readLine(std::istream& in, AsciiString& str, bool (*is_delimiter)(char));
  char* readLine(std::istream& in);

  AsciiString* readWords(std::istream& in, std::size_t& count, bool (*is_delimiter)(char));
}

#endif
