#ifndef SEQUENCE_PROPERTY_HPP
#define SEQUENCE_PROPERTY_HPP

#include <cstddef>

namespace semenov
{
  class SequenceProperty
  {
  public:
    virtual ~SequenceProperty() = default;
    void operator()(int value);
    std::size_t operator()() const;

  private:
    virtual void next(int value) = 0;
    virtual std::size_t result() const = 0;
  };
}

#endif
