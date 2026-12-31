#include <cstddef>
#include <iostream>
#include <new>
#include <stdexcept>
#include "ascii-string.hpp"

namespace baskakov
{
  char* replaceSymbol(char* dest, const char* src, char old_char, char new_char) noexcept
  {
    if ((dest == nullptr) || (src == nullptr))
    {
      return dest;
    }

    char* target = dest;
    while (*src != '\0')
    {
      if (*src == old_char)
      {
        *target = new_char;
      }
      else
      {
        *target = *src;
      }
      ++src;
      ++target;
    }
    *target = '\0';

    return dest;
  }

  AsciiString replaceSymbol(const AsciiString& src, char old_char, char new_char)
  {
    AsciiString result(src);
    for (std::size_t i = 0; i < result.size(); ++i)
    {
      if (result[i] == old_char)
      {
        result[i] = new_char;
      }
    }
    return result;
  }

  std::size_t getLength(const char* str) noexcept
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
}

int main()
{
  constexpr char target_char = 'c';
  constexpr char replacement_char = 'b';

  baskakov::AsciiString* words = nullptr;
  std::size_t word_count = 0;

  try
  {
    words = baskakov::readWords(std::cin, word_count, baskakov::isWhitespace);
    if (word_count == 0)
    {
      delete[] words;
      std::cerr << "Empty input\n";
      return 1;
    }

    for (std::size_t i = 0; i < word_count; ++i)
    {
      words[i] = baskakov::replaceSymbol(words[i], target_char, replacement_char);
    }

    for (std::size_t i = 0; i < word_count; ++i)
    {
      if (i > 0)
      {
        std::cout << ' ';
      }
      std::cout << words[i].cStr();
    }
    std::cout << '\n';

    delete[] words;
    return 0;
  }
  catch (const std::bad_alloc&)
  {
    delete[] words;
    std::cerr << "Unable to allocate dynamic memory\n";
    return 1;
  }
  catch (const std::exception&)
  {
    delete[] words;
    std::cerr << "Error\n";
    return 1;
  }
}
