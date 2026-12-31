#include "matrix.hpp"

bool sapozhkov::readMatrix(std::istream& in, int* matrix, int count)
{
  for (int i = 0; i < count; ++i)
  {
    if (!(in >> matrix[i]))
    {
      return false;
    }
  }
  return true;
}
