#include <cctype>
#include <iostream>
#include <new>

#include "ascii-string.hpp"
#include "frequent-top.hpp"
#include "read-words.hpp"

namespace himich {
  bool isSpace(char ch);
}

int main()
{
  himich::String* words = nullptr;
  std::size_t count = 0;

  try {
    words = himich::readWords(std::cin, count, himich::isSpace);
  } catch (const std::bad_alloc&) {
    std::cerr << "Unable to allocate dynamic memory\n";
    return 1;
  }

  if (count == 0) {
    delete[] words;
    std::cerr << "Empty input\n";
    return 1;
  }

  for (std::size_t i = 0; i < count; ++i) {
    char result[himich::top_size + 1] = {};
    himich::getFrequentTop(result, words[i].cStr());
    std::cout << result << '\n';
  }

  delete[] words;
  return 0;
}

bool himich::isSpace(char ch)
{
  return std::isspace(static_cast< unsigned char >(ch)) != 0;
}
