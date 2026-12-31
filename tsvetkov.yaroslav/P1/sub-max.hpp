#ifndef SUB_MAX_HPP
#define SUB_MAX_HPP

#include "is-seq-property.hpp"
#include "max.hpp"

namespace tsvetkov
{
  struct SubMax: ISeqProperty
  {
    Max max;
    int value = 0;
    bool ready = false;

  private:
    int result() const override;
    void next(int i) override;
  };
}

#endif
