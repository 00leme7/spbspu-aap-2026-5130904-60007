#include "variants.hpp"

int sapozhkov::findLongestSeries(const int* matrix, int rows, int cols)
{
  if (rows == 0)
  {
    return 0;
  }
  int best_of_best = 0;
  int rows_best = 0;
  for (int i = 0; i < rows; ++i)
  {
    int current_series = 1;
    int max_best_in_row = 1;
    for (int j = 0; j < (cols - 1); ++j)
    {
      if (matrix[i * cols + j] == matrix[i * cols + j + 1])
      {
        ++current_series;
        if (max_best_in_row < current_series)
        {
          max_best_in_row = current_series;
        }
      }
      else
      {
        current_series = 1;
      }
    }
    if (max_best_in_row > best_of_best)
    {
      best_of_best = max_best_in_row;
      rows_best = i;
    }
  }
  return rows_best + 1;
}
