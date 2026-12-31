#include "seq_property.hpp"

void krasilov::ISeqProperty::operator()(int value)
{
  next(value);
}

std::size_t krasilov::ISeqProperty::operator()() const
{
  return result();
}
