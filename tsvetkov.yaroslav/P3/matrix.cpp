#include "matrix.hpp"

bool tsvetkov::readMatrix(std::istream& in, int* matrix, int rows, int cols)
{
  for (int i = 0; i < rows * cols; i++)
  {
    if (!(in >> matrix[i]))
    {
      return false;
    }
  }
  return true;
}

void tsvetkov::writeMatrix(std::ostream& out, const int* matrix, int rows, int cols)
{
  out << rows << " " << cols << " ";
  for (int i = 0; i < rows * cols; i++)
  {
    out << matrix[i] << " ";
  }
}
