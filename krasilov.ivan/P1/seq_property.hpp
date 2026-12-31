#ifndef SEQ_PROPERTY_HPP
#define SEQ_PROPERTY_HPP

#include <cstddef>

namespace krasilov
{
  class ISeqProperty
  {
  public:
    virtual ~ISeqProperty() = default;
    void operator()(int value);
    std::size_t operator()() const;

  private:
    virtual void next(int value) = 0;
    virtual std::size_t result() const = 0;
  };
}

#endif
