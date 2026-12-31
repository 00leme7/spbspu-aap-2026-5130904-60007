#include <cctype>
#include <new>
#include <iostream>
#include <cstddef>
#include <memory>
#include "word-array.hpp"

namespace shibaev {
  const std::size_t alphabet_size = 26;
  const int error_code = 1;

  bool isSpace(char ch);
  std::size_t distinctLetters(const char *str);
}

int main()
{
  std::unique_ptr< shibaev::AsciiString[] > words;
  std::size_t count = 0;

  try {
    if (!(shibaev::readWords(std::cin, words, count, shibaev::isSpace))) {
      std::cerr << "Invalid input\n";
      return shibaev::error_code;
    }
  } catch (const std::bad_alloc &) {
    std::cerr << "Memory allocation failed\n";
    return shibaev::error_code;
  }

  for (std::size_t i = 0; i < count; ++i) {
    std::cout << shibaev::distinctLetters(words[i].data()) << '\n';
  }
  std::cout.flush();

  if (!std::cout) {
    std::cerr << "Output error\n";
    return shibaev::error_code;
  }

  return 0;
}

bool shibaev::isSpace(char ch)
{
  return std::isspace(static_cast< unsigned char >(ch)) != 0;
}

std::size_t shibaev::distinctLetters(const char *const str)
{
  if (str == nullptr) {
    return 0;
  }

  bool letters[shibaev::alphabet_size]{};
  std::size_t i = 0;

  while (str[i] != '\0') {
    const char c = static_cast< char >(std::tolower(static_cast< unsigned char >(str[i])));
    if ((c >= 'a') && (c <= 'z')) {
      letters[c - 'a'] = true;
    }
    i++;
  }

  std::size_t count = 0;
  for (i = 0; i < shibaev::alphabet_size; i++) {
    if (letters[i]) {
      count++;
    }
  }

  return count;
}
