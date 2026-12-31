#include "div-rem.hpp"

bool sapozhkov::countDivisible(std::istream& in, size_t& count, size_t& total)
{
  int current = 0;
  int previous = 0;
  while ((in >> current) && (current != 0))
  {
    ++total;
    if (total != 1 && (current % previous) == 0)
    {
      ++count;
    }
    previous = current;
  }
  return !in.fail();
}
