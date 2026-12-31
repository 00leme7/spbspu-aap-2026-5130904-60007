#ifndef RUN_HPP
#define RUN_HPP

#include "prop.hpp"

namespace kugushev
{
  class Run: public Prop
  {
  public:
    Run();

  private:
    void next(int current) override;
    std::size_t result() const override;

    std::size_t run_;
    std::size_t max_run_;
  };
}

#endif
