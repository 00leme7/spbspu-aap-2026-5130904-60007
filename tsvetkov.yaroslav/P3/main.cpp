#include <cstring>
#include <fstream>
#include <iostream>
#include <new>
#include "matrix.hpp"
#include "variants.hpp"

int main(int argc, char* argv[])
{
  if (argc < 4)
  {
    std::cerr << "Недостаточно аргументов\n";
    return 2;
  }
  if (argc > 4)
  {
    std::cerr << "Слишком много аргументов\n";
    return 2;
  }
  const bool first = std::strcmp(argv[1], "1") == 0;
  const bool second = std::strcmp(argv[1], "2") == 0;
  if (!first && !second)
  {
    std::cerr << "Первый параметр должен быть 1 или 2\n";
    return 2;
  }

  std::ifstream file(argv[2]);
  int rows = 0;
  int cols = 0;
  if (!(file >> rows >> cols) || rows < 0 || cols < 0)
  {
    std::cerr << "Некорректные размеры матрицы\n";
    return 2;
  }

  constexpr int max_size = 10000;
  int fixed[max_size] = {};
  int* matrix = nullptr;
  if (first)
  {
    if (rows * cols > max_size)
    {
      std::cerr << "Матрица слишком большая\n";
      return 2;
    }
    matrix = fixed;
  }
  else
  {
    try
    {
      matrix = new int[rows * cols];
    }
    catch (const std::bad_alloc&)
    {
      std::cerr << "Недостаточно памяти\n";
      return 2;
    }
  }

  if (!tsvetkov::readMatrix(file, matrix, rows, cols))
  {
    if (second)
    {
      delete[] matrix;
    }
    std::cerr << "Матрица задана неверно\n";
    return 2;
  }
  tsvetkov::addLayers(matrix, rows, cols);
  std::ofstream out(argv[3]);
  tsvetkov::writeMatrix(out, matrix, rows, cols);
  if (second)
  {
    delete[] matrix;
  }
  return 0;
}
