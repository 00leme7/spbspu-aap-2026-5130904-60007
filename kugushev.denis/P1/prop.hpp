#ifndef PROP_HPP
#define PROP_HPP

#include <cstddef>

namespace kugushev
{
  class Prop
  {
  public:
    void operator()(int current);
    std::size_t operator()() const;
    virtual ~Prop() = default;

  private:
    virtual void next(int current) = 0;
    virtual std::size_t result() const = 0;
  };
}

#endif
