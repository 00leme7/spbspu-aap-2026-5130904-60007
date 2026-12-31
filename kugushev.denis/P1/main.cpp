#include "run.hpp"

#include <exception>
#include <iostream>

int main()
{
  kugushev::Run even_run;
  kugushev::Prop& property = even_run;
  const char* error = nullptr;
  for (int current = 0;;)
  {
    if (!(std::cin >> current))
    {
      std::cerr << "Incorrect data" << "\n";
      return 1;
    }
    if (current == 0)
    {
      break;
    }
    if (error == nullptr)
    {
      try
      {
        property(current);
      }
      catch (const std::exception&)
      {
        error = "Cant calculate";
      }
    }
  }

  if (error != nullptr)
  {
    std::cerr << error << '\n';
    return 2;
  }
  std::cout << property() << '\n';
  return 0;
}
