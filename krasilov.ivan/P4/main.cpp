#include <cctype>
#include <exception>
#include <iostream>
#include "digits.hpp"
#include "read_string.hpp"

namespace krasilov {
  bool isSpace(char ch)
  {
    return std::isspace(static_cast< unsigned char >(ch)) != 0;
  }
}

int main()
{
  try {
    const auto words = krasilov::readWords(std::cin, krasilov::isSpace);
    if (words.size() == 0) {
      std::cerr << "Empty input!\n";
      return 1;
    }
    for (std::size_t i{0}; i < words.size(); ++i) {
      std::cout << krasilov::hasRepeatingDigits(words[i].cStr()) << '\n';
    }
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
  return 0;
}
