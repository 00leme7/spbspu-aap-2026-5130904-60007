#include "is-seq-property.hpp"

int tsvetkov::ISeqProperty::operator()() const
{
  return result();
}

void tsvetkov::ISeqProperty::operator()(int i)
{
  next(i);
}
