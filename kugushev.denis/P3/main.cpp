#include "matrix.hpp"

#include <cstdlib>
#include <fstream>
#include <iostream>

int main(int argc, char* argv[])
{
  if (argc < 4)
  {
    std::cerr << "Not enough arguments" << "\n";
    return 1;
  }
  else if (argc > 4)
  {
    std::cerr << "Too many arguments" << "\n";
    return 1;
  }

  char* end = nullptr;
  const long mode = std::strtol(argv[1], &end, 10);
  if (end == argv[1] || *end != '\0')
  {
    std::cerr << "First parameter is not a number" << "\n";
    return 1;
  }
  if (mode != 1 && mode != 2)
  {
    std::cerr << "First parameter is out of range" << "\n";
    return 1;
  }

  std::ifstream input(argv[2]);
  if (!input.is_open())
  {
    std::cerr << "Cannot open input file" << "\n";
    return 2;
  }

  int rows = 0;
  int cols = 0;
  if (!(input >> rows >> cols) || rows < 0 || cols < 0)
  {
    std::cerr << "Invalid matrix dimensions" << "\n";
    return 2;
  }

  const std::size_t count = rows * cols;
  const std::size_t capacity = 10000;
  int static_matrix[capacity];
  int* dynamic_matrix = nullptr;
  int* matrix = static_matrix;

  if (mode == 1 && count > capacity)
  {
    std::cerr << "Matrix is too big for static array" << "\n";
    return 2;
  }
  if (mode == 2 && count != 0)
  {
    dynamic_matrix = new int[count];
    matrix = dynamic_matrix;
  }

  if (!kugushev::readMatrix(input, matrix, count))
  {
    std::cerr << "Invalid data" << "\n";
    delete[] dynamic_matrix;
    return 2;
  }

  std::ofstream output(argv[3]);
  if (!output.is_open())
  {
    std::cerr << "Cannot open output file" << "\n";
    delete[] dynamic_matrix;
    return 2;
  }

  output << kugushev::maxDiagonalSum(matrix, rows, cols) << '\n';

  delete[] dynamic_matrix;
  return 0;
}
