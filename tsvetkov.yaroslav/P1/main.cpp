#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "is-seq-property.hpp"
#include "sub-max.hpp"

int main()
{
  tsvetkov::SubMax sub_max;
  constexpr std::size_t n = 1;
  tsvetkov::ISeqProperty* const props[n] = {&sub_max};

  int value = 0;
  while ((std::cin >> value) && (value != 0))
  {
    for (std::size_t i = 0; i < n; i++)
    {
      (*props[i])(value);
    }
  }
  if (!std::cin)
  {
    std::cerr << "Некорректные входные данные\n";
    return 1;
  }

  int code = 0;
  for (std::size_t i = 0; i < n; i++)
  {
    try
    {
      std::cout << (*props[i])() << "\n";
    }
    catch (const std::logic_error& e)
    {
      std::cerr << e.what() << "\n";
      code = 2;
    }
  }
  return code;
}
