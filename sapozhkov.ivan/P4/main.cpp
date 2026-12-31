#include "has-same.hpp"
#include "read-line.hpp"
#include <iostream>
#include <new>

int main()
{
  const char* const second = "abs";
  size_t size = 0;
  char* str = nullptr;
  try
  {
    str = sapozhkov::readLine(std::cin, size);
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Not enough memory" << '\n';
    return 1;
  }
  if (size == 0 && std::cin.eof())
  {
    delete[] str;
    std::cerr << "No input\n";
    return 1;
  }
  std::cout << sapozhkov::hasSame(str, second) << '\n';
  delete[] str;
}
