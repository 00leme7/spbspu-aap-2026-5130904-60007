#include "matrix-variants.hpp"
#include "array-utils.hpp"

int baskakov::countSaddlePoints(const int* matrix, int rows_num, int columns_num) noexcept
{
  if ((matrix == nullptr) || (rows_num <= 0) || (columns_num <= 0)) {
    return 0;
  }

  int cnt = 0;
  for (int i = 0; i < rows_num; ++i) {
    const int* const row = &matrix[i * columns_num];
    for (int j = 0; j < columns_num; ++j) {
      const int current = row[j];
      if (!isMinInArray(row, columns_num, 1, current)) {
        continue;
      }
      const int* const col = &matrix[j];
      if (isMaxInArray(col, rows_num, columns_num, current)) {
        ++cnt;
      }
    }
  }
  return cnt;
}
