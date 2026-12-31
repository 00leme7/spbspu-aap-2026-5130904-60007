#include <exception>
#include <iostream>
#include "inc_seq_counter.hpp"

int main()
{
  krasilov::IncSeqCounter counter;
  krasilov::ISeqProperty& property = counter;
  int value{0};
  try
  {
    while (std::cin >> value)
    {
      if (value == 0)
      {
        std::cout << property() << '\n';
        return 0;
      }
      property(value);
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 2;
  }
  std::cerr << "Invalid input sequence\n";
  return 1;
}
