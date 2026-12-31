#include "greater-less.hpp"
#include <iostream>

int main()
{
  semenov::GreaterLess greaterLess;
  semenov::SequenceProperty& property = greaterLess;
  int value = 0;
  while (std::cin >> value && value != 0)
  {
    property(value);
  }
  if (!std::cin)
  {
    std::cerr << "Incorrect input\n";
    return 1;
  }
  std::cout << property() << '\n';
  return 0;
}
