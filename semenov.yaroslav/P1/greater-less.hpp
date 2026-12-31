#ifndef GREATER_LESS_HPP
#define GREATER_LESS_HPP

#include "sequence-property.hpp"

namespace semenov
{
  class GreaterLess final: public SequenceProperty
  {
  private:
    void next(int value) override;
    std::size_t result() const override;

    int previous_ = 0;
    int beforePrevious_ = 0;
    unsigned seen_ = 0;
    std::size_t count_ = 0;
  };
}

#endif
