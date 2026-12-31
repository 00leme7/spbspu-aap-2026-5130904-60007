#include "greater-less.hpp"

void semenov::GreaterLess::next(int value)
{
  if (seen_ == 2 && beforePrevious_ > previous_ && previous_ > value)
  {
    ++count_;
  }
  if (seen_ < 2)
  {
    ++seen_;
  }
  beforePrevious_ = previous_;
  previous_ = value;
}

std::size_t semenov::GreaterLess::result() const
{
  return count_;
}
