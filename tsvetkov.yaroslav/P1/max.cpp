#include "max.hpp"
#include <stdexcept>

int tsvetkov::Max::result() const
{
  if (!ready)
  {
    throw std::logic_error("Последовательность пуста");
  }
  return value;
}

void tsvetkov::Max::next(int i)
{
  if (!ready || i > value)
  {
    value = i;
    ready = true;
  }
}
