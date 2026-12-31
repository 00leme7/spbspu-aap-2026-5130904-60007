#include "local-minima.hpp"
#include "matrix-io.hpp"
#include <iostream>
#include <fstream>
#include <cstddef>
#include <exception>
#include <sstream>

namespace shibaev {
  const int expected_argc = 4;
  const int argument_error = 1;
  const int data_error = 2;
  const int stack_mode = 1;
  const int dynamic_mode = 2;
  const std::size_t max_stack_size = 10000;
}

int main(int argc, char *argv[])
{
  if (argc < shibaev::expected_argc) {
    std::cerr << "Not enough arguments\n";
    return shibaev::argument_error;
  }
  if (argc > shibaev::expected_argc) {
    std::cerr << "Too many arguments\n";
    return shibaev::argument_error;
  }

  int mode = 0;
  std::stringstream argument(argv[1]);
  if (!(argument >> mode) || !argument.eof()) {
    std::cerr << "First parameter is not a number\n";
    return shibaev::argument_error;
  }
  if ((mode != shibaev::stack_mode) && (mode != shibaev::dynamic_mode)) {
    std::cerr << "First parameter is out of range\n";
    return shibaev::argument_error;
  }

  std::ifstream file(argv[2]);
  if (!file.is_open()) {
    std::cerr << "Cannot open input file\n";
    return shibaev::data_error;
  }

  std::size_t rows = 0;
  std::size_t columns = 0;
  const char *const dimensions_error = shibaev::readDimensions(file, rows, columns);
  if (dimensions_error) {
    std::cerr << dimensions_error << '\n';
    return shibaev::data_error;
  }
  const std::size_t total = rows * columns;

  int stack_matrix[shibaev::max_stack_size] = {};
  int *dynamic_matrix = nullptr;
  int *matrix = stack_matrix;
  if (mode == shibaev::stack_mode) {
    if (total > shibaev::max_stack_size) {
      std::cerr << "Matrix exceeds max stack size\n";
      return shibaev::data_error;
    }
  } else {
    try {
      dynamic_matrix = new int[total]{};
    } catch (const std::exception &) {
      std::cerr << "Cannot allocate matrix\n";
      return shibaev::data_error;
    }
    matrix = dynamic_matrix;
  }

  const char *const read_error = shibaev::readMatrix(file, matrix, total);
  if (read_error) {
    delete[] dynamic_matrix;
    std::cerr << read_error << '\n';
    return shibaev::data_error;
  }

  const std::size_t count = shibaev::countLocalMinima(matrix, rows, columns);
  delete[] dynamic_matrix;

  std::ofstream out(argv[3]);
  if (!out.is_open()) {
    std::cerr << "Cannot open output file\n";
    return shibaev::data_error;
  }
  out << count << '\n';
  out.close();
  if (!out) {
    std::cerr << "Cannot write output file\n";
    return shibaev::data_error;
  }
  return 0;
}
