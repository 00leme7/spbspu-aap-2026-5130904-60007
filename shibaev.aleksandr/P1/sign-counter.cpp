#include "sign-counter.hpp"

namespace shibaev {
  SignCounter::SignCounter():
    last_sign_(0),
    count_(0)
  {}

  void SignCounter::next(int value)
  {
    if (value == 0) {
      return;
    }
    const int sign = value < 0 ? -1 : 1;
    if (last_sign_ != 0 && last_sign_ != sign) {
      ++count_;
    }
    last_sign_ = sign;
  }

  std::size_t SignCounter::result() const
  {
    return count_;
  }
}
