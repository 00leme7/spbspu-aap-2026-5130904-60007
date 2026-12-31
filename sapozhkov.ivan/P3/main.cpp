#include "matrix.hpp"
#include "variants.hpp"
#include <iostream>
#include <fstream>

int main(int argc, char** argv)
{
  const int argcCount = 4;
  const int maxElements = 10000;
  if (argc < argcCount)
  {
    std::cerr << "Not enough arguments" << '\n';
    return 1;
  }
  if (argc > argcCount)
  {
    std::cerr << "Too many arguments" << '\n';
    return 1;
  }
  int num = 0;
  if (argv[1][0] == '1' && argv[1][1] == '\0')
  {
    num = 1;
  }
  else if (argv[1][0] == '2' && argv[1][1] == '\0')
  {
    num = 2;
  }
  else if (argv[1][1] != '\0')
  {
    std::cerr << "First parameter is not a number" << '\n';
    return 1;
  }
  else
  {
    std::cerr << "First parameter is out of range" << '\n';
    return 1;
  }
  std::ifstream input(argv[2]);
  int rows = 0;
  int cols = 0;
  input >> rows >> cols;
  if (!input)
  {
    std::cerr << "Can't read matrix" << '\n';
    return 2;
  }
  if (rows < 0 || cols < 0)
  {
    std::cerr << "Rows and Cols must be non-negative" << '\n';
    return 2;
  }
  if ((rows == 0 && cols > 0) || (rows > 0 && cols == 0))
  {
    std::cerr << "Incorrect input" << '\n';
    return 2;
  }
  int fixed[maxElements];
  int* matrix = nullptr;
  if (num == 1)
  {
    if ((rows * cols) > maxElements)
    {
      std::cerr << "Too many entries" << '\n';
      return 2;
    }
    matrix = fixed;
  }
  else
  {
    matrix = new int[rows * cols];
  }
  if (!sapozhkov::readMatrix(input, matrix, rows * cols))
  {
    std::cerr << "Incorrect input" << '\n';
    if (num == 2)
    {
      delete[] matrix;
    }
    return 2;
  }
  std::ofstream output(argv[3]);
  output << sapozhkov::findLongestSeries(matrix, rows, cols) << '\n';
  if (num == 2)
  {
    delete[] matrix;
  }
  return 0;
}
