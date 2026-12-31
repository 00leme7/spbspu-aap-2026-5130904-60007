#ifndef IS_SEQ_PROPERTY_HPP
#define IS_SEQ_PROPERTY_HPP

namespace tsvetkov
{
  struct ISeqProperty
  {
    int operator()() const;
    void operator()(int i);
    virtual ~ISeqProperty() = default;

  private:
    virtual int result() const = 0;
    virtual void next(int i) = 0;
  };
}

#endif
