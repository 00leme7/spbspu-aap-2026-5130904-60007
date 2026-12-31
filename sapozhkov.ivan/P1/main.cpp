#include "div-rem.hpp"
#include <iostream>
#include <cstddef>

int main()
{
  const int notEnoughCode = 2;
  size_t count = 0;
  size_t total = 0;
  if (!sapozhkov::countDivisible(std::cin, count, total))
  {
    std::cerr << "Incorrect input" << '\n';
    return 1;
  }
  if (total <= 1)
  {
    std::cerr << "Not enough data" << '\n';
    return notEnoughCode;
  }
  std::cout << count << '\n';
  return 0;
}
