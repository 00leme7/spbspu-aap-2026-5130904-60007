#include "matrix-io.hpp"
#include "spiral.hpp"
#include <iostream>
#include <cstring>
#include <fstream>
#include <limits>
#include <memory>
#include <new>

int main(int argc, char* argv[])
{
  if (argc != 4)
  {
    std::cerr << "wrong number of arguments\n";
    return 1;
  }
  std::cout << "Mode: " << argv[1] << '\n';
  std::cout << "Input: " << argv[2] << '\n';
  std::cout << "Output: " << argv[3] << '\n';

  if (std::strcmp(argv[1], "1") != 0 && std::strcmp(argv[1], "2") != 0)
  {
    std::cerr << "Invalid mode\n";
    return 1;
  }

  std::ifstream input(argv[2]);
  int rows = 0;
  int cols = 0;
  input >> rows >> cols;
  if (input.fail())
  {
    std::cerr << "Invalid input file format\n";
    return 2;
  }
  std::cout << rows << " " << cols << '\n';

  constexpr std::size_t capacity = 10000;
  const bool dynamic = std::strcmp(argv[1], "2") == 0;
  if (rows < 0 || cols < 0 || (cols != 0 && rows > std::numeric_limits< int >::max() / cols))
  {
    std::cerr << "Invalid matrix size\n";
    return 2;
  }
  const std::size_t count = static_cast< std::size_t >(rows) * cols;
  if (!dynamic && count > capacity)
  {
    std::cerr << "Matrix does not fit into the fixed array\n";
    return 2;
  }

  int fixed[capacity];
  std::unique_ptr< int[] > storage;
  if (dynamic)
  {
    try
    {
      storage.reset(new int[count]);
    }
    catch (const std::bad_alloc&)
    {
      std::cerr << "Not enough memory\n";
      return 2;
    }
  }
  int* const arr = dynamic ? storage.get() : fixed;
  if (!semenov::readMatrix(input, arr, count))
  {
    std::cerr << "Invalid input file format\n";
    return 2;
  }
  semenov::subtractSpiral(arr, rows, cols);

  std::ofstream output(argv[3]);
  if (!output)
  {
    std::cerr << "Failed to open output file\n";
    return 2;
  }
  semenov::writeMatrix(output, arr, rows, cols);
  return 0;
}
