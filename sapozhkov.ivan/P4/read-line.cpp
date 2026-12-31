#include "read-line.hpp"
#include "expand.hpp"

char* sapozhkov::readLine(std::istream& in, size_t& size)
{
  size_t cap = 10;
  char* str = new char[cap];
  char c = 0;
  in >> std::noskipws;
  while (in >> c && c != '\n')
  {
    if (size + 1 == cap)
    {
      char* bigger = nullptr;
      try
      {
        bigger = expand(str, size, cap * 2);
      }
      catch (...)
      {
        delete[] str;
        throw;
      }
      delete[] str;
      str = bigger;
      cap *= 2;
    }
    str[size] = c;
    ++size;
  }
  str[size] = '\0';
  return str;
}
