#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <string>
#include "array-utils.hpp"
#include "matrix-variants.hpp"

namespace baskakov {
  constexpr int expected_argc = 4;
  constexpr int err_args = 1;
  constexpr int err_data = 2;
  constexpr int mode_stack = 1;
  constexpr int mode_dynamic = 2;
  constexpr int max_stack_size = 10000;
}

int main(int argc, char* argv[])
{
  if (argc < baskakov::expected_argc) {
    std::cerr << "Not enough arguments\n";
    return baskakov::err_args;
  }
  if (argc > baskakov::expected_argc) {
    std::cerr << "Too many arguments\n";
    return baskakov::err_args;
  }

  int mode = 0;
  try {
    std::size_t char_num = 0;
    const std::string arg_str(argv[1]);
    mode = std::stoi(arg_str, &char_num);
    if (arg_str.length() != char_num) {
      std::cerr << "First parameter is not a number\n";
      return baskakov::err_args;
    }
  } catch (const std::exception&) {
    std::cerr << "First parameter is not a number\n";
    return baskakov::err_args;
  }

  if ((mode != baskakov::mode_stack) && (mode != baskakov::mode_dynamic)) {
    std::cerr << "First parameter is out of range\n";
    return baskakov::err_args;
  }

  std::ifstream file(argv[2]);
  if (!file.is_open()) {
    std::cerr << "Cannot open input file\n";
    return baskakov::err_data;
  }

  int rows_num = 0;
  int columns_num = 0;
  if (!(file >> rows_num >> columns_num)) {
    std::cerr << "Invalid matrix dimensions\n";
    return baskakov::err_data;
  }

  if ((rows_num < 0) || (columns_num < 0)) {
    std::cerr << "Dimensions cannot be negative\n";
    return baskakov::err_data;
  }

  std::ofstream out(argv[3]);
  if (!out.is_open()) {
    std::cerr << "Cannot open output file\n";
    return baskakov::err_data;
  }

  const int total = rows_num * columns_num;

  int stack_matrix[baskakov::max_stack_size];
  int* dynamic_matrix = nullptr;
  int* matrix = nullptr;

  if (mode == baskakov::mode_stack) {
    if (total > baskakov::max_stack_size) {
      std::cerr << "Matrix exceeds max stack size\n";
      return baskakov::err_data;
    }
    matrix = stack_matrix;
  } else {
    dynamic_matrix = new int[total];
    matrix = dynamic_matrix;
  }

  if (!baskakov::readArray(file, matrix, total)) {
    delete[] dynamic_matrix;
    std::cerr << "Invalid matrix data\n";
    return baskakov::err_data;
  }

  std::string extra;
  if (file >> extra) {
    delete[] dynamic_matrix;
    std::cerr << "Extra data in file\n";
    return baskakov::err_data;
  }

  const int cnt = baskakov::countSaddlePoints(matrix, rows_num, columns_num);
  delete[] dynamic_matrix;

  out << cnt << "\n";
  return 0;
}
