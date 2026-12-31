#include "matrix-io.hpp"
#include <istream>
#include <string>

const char *shibaev::readDimensions(std::istream &file, std::size_t &rows, std::size_t &columns)
{
  int rows_number = 0;
  int columns_number = 0;
  if (!(file >> rows_number >> columns_number)) {
    return "Invalid matrix dimensions";
  }
  if ((rows_number < 0) || (columns_number < 0)) {
    return "Dimensions cannot be negative";
  }

  rows = static_cast< std::size_t >(rows_number);
  columns = static_cast< std::size_t >(columns_number);
  const std::size_t size_limit = static_cast< std::size_t >(-1);
  if ((columns != 0) && (rows > size_limit / sizeof(int) / columns)) {
    return "Matrix dimensions are too large";
  }
  return nullptr;
}

const char *shibaev::readMatrix(std::istream &file, int *const matrix, std::size_t total)
{
  for (std::size_t i = 0; i < total; ++i) {
    if (!(file >> matrix[i])) {
      return "Invalid matrix data";
    }
  }

  std::string extra;
  if (file >> extra) {
    return "Extra data in file";
  }
  if (!file.eof() || file.bad()) {
    return "Cannot read input file";
  }
  return nullptr;
}
