#include "sequence-property.hpp"

void semenov::SequenceProperty::operator()(int value)
{
  next(value);
}

std::size_t semenov::SequenceProperty::operator()() const
{
  return result();
}
