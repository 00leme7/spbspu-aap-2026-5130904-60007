#include "seq-property.hpp"

namespace shibaev {
  void ISeqProperty::operator()(int value)
  {
    next(value);
  }

  std::size_t ISeqProperty::operator()() const
  {
    return result();
  }
}
