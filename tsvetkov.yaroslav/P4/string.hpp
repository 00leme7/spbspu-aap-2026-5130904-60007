#ifndef STRING_HPP
#define STRING_HPP

#include <cstddef>

namespace tsvetkov
{
  class String
  {
  public:
    String();
    String(std::size_t n, char c);
    String(const String& other);
    String(String&& other) noexcept;
    String& operator=(const String& other);
    String& operator=(String&& other) noexcept;
    ~String();

    void insert(std::size_t pos, char c);
    void insert(std::size_t pos, const char* str);
    void erase(std::size_t pos, std::size_t n);
    void pushBack(char c);
    void clear() noexcept;
    void reserve(std::size_t cap);
    std::size_t capacity() const noexcept;

    char& operator[](std::size_t i);
    const char& operator[](std::size_t i) const;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    const char* cStr() const noexcept;
    char* data() noexcept;
    const char* data() const noexcept;

  private:
    char* data_;
    std::size_t size_;
    std::size_t cap_;
  };
}

#endif
