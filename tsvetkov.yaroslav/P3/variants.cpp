#include "variants.hpp"
#include <algorithm>

void tsvetkov::addLayers(int* matrix, int rows, int cols)
{
  for (int i = 0; i < rows; i++)
  {
    for (int j = 0; j < cols; j++)
    {
      const int layer = std::min({i, rows - 1 - i, j, cols - 1 - j}) + 1;
      matrix[i * cols + j] += layer;
    }
  }
}
