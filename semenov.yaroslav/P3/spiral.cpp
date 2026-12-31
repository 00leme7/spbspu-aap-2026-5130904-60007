#include "spiral.hpp"

void semenov::subtractSpiral(int* const arr, int rows, int cols)
{
  int top = 0;
  int bottom = rows - 1;
  int left = 0;
  int right = cols - 1;
  int subtrahend = 1;
  for (; (bottom >= top) && (right >= left);)
  {
    for (int i = bottom; i >= top; --i)
    {
      arr[i * cols + left] -= subtrahend;
      ++subtrahend;
    }
    ++left;
    for (int i = left; (i <= right) && (top <= bottom); ++i)
    {
      arr[top * cols + i] -= subtrahend;
      ++subtrahend;
    }
    ++top;
    for (int i = top; (i <= bottom) && (left <= right); ++i)
    {
      arr[i * cols + right] -= subtrahend;
      ++subtrahend;
    }
    --right;
    for (int i = right; (i >= left) && (top <= bottom); --i)
    {
      arr[bottom * cols + i] -= subtrahend;
      ++subtrahend;
    }
    --bottom;
  }
}
