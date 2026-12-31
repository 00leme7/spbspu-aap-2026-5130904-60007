#ifndef MAX_HPP
#define MAX_HPP

#include "is-seq-property.hpp"

namespace tsvetkov
{
  struct Max: ISeqProperty
  {
    int value = 0;
    bool ready = false;

  private:
    int result() const override;
    void next(int i) override;
  };
}

#endif
