#ifndef SIGN_COUNTER_HPP
#define SIGN_COUNTER_HPP

#include "seq-property.hpp"

namespace shibaev {
  class SignCounter: public ISeqProperty {
  public:
    SignCounter();
  private:
    void next(int value) override;
    std::size_t result() const override;
    int last_sign_;
    std::size_t count_;
  };
}

#endif
