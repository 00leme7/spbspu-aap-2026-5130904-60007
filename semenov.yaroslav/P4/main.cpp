#include "read-line.hpp"
#include "lat-two.hpp"

#include <cctype>
#include <iostream>
#include <new>

int main()
{
  try
  {
    std::unique_ptr< semenov::AsciiString[] > words;
    std::size_t count = 0;
    if (!semenov::readLine(std::cin, words, count, std::isspace))
    {
      std::cerr << "No input or input error\n";
      return 1;
    }
    const char* const second = "def ghk";
    constexpr std::size_t resultSize = 27;
    char result[resultSize] = {};
    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << semenov::collectLetters(words[i].cStr(), second, result) << '\n';
    }
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Not enough memory\n";
    return 1;
  }
  return 0;
}
