#include <cctype>
#include <cstddef>
#include <iostream>
#include <new>
#include "read-line.hpp"
#include "remove-latin.hpp"
#include "string.hpp"

namespace
{
  int isSpace(int c)
  {
    return std::isspace(c);
  }
}

int main()
{
  std::size_t n = 0;
  tsvetkov::String* words = nullptr;
  try
  {
    words = tsvetkov::readWords(std::cin, n, isSpace);
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Недостаточно памяти\n";
    return 1;
  }
  if (n == 0 && std::cin.eof() && std::cin.gcount() == 0)
  {
    delete[] words;
    std::cerr << "Нет входных данных\n";
    return 3;
  }

  int code = 0;
  try
  {
    for (std::size_t i = 0; i < n; ++i)
    {
      tsvetkov::String result(words[i].size(), '\0');
      if (tsvetkov::removeLatin(words[i].cStr(), result.data()) == nullptr)
      {
        std::cerr << "Некорректный аргумент\n";
        code = 2;
        break;
      }
      std::cout << result.cStr() << "\n";
    }
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Недостаточно памяти\n";
    code = 1;
  }
  delete[] words;
  return code;
}
