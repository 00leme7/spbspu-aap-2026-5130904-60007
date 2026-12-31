#include "inc_seq_counter.hpp"
#include <limits>
#include <stdexcept>

void krasilov::IncSeqCounter::next(int value)
{
  if (has_previous_ && value > previous_)
  {
    if (count_ == std::numeric_limits< std::size_t >::max())
    {
      throw std::overflow_error("INC-SEQ counter overflow");
    }
    ++count_;
  }
  previous_ = value;
  has_previous_ = true;
}

std::size_t krasilov::IncSeqCounter::result() const
{
  return count_;
}
