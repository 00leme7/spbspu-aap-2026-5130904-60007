#ifndef INC_SEQ_COUNTER_HPP
#define INC_SEQ_COUNTER_HPP

#include "seq_property.hpp"

namespace krasilov
{
  class IncSeqCounter final: public ISeqProperty
  {
  private:
    void next(int value) override;
    std::size_t result() const override;

    std::size_t count_{0};
    int previous_{0};
    bool has_previous_{false};
  };
}

#endif
