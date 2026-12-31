#include "sub-max.hpp"
#include <stdexcept>

int tsvetkov::SubMax::result() const
{
  if (!ready)
  {
    throw std::logic_error("Последовательность слишком короткая");
  }
  return value;
}

void tsvetkov::SubMax::next(int i)
{
  if (!max.ready)
  {
    max(i);
  }
  else if (i > max.value)
  {
    value = max.value;
    ready = true;
    max(i);
  }
  else if (!ready || i > value)
  {
    value = i;
    ready = true;
  }
}
