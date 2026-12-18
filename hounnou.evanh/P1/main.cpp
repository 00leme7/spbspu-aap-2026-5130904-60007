#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace hounnou {
  class ISeqProperty {
  public:
    std::size_t operator()() const
    {
      return result();
    }

    void operator()(int value)
    {
      next(value);
    }

    virtual ~ISeqProperty() = default;

  private:
    virtual std::size_t result() const = 0;
    virtual void next(int value) = 0;
  };

  class SumDuplicateProperty: public ISeqProperty {
  public:
    SumDuplicateProperty():
      previous1_(0),
      previous2_(0),
      count_(0),
      matches_(0)
    {}

  private:
    std::size_t result() const override
    {
      if (count_ < 3) {
        throw std::runtime_error("Not enough data");
      }

      return matches_;
    }

    void next(int value) override
    {
      if (count_ >= 2) {
        const long long sum = static_cast< long long >(previous1_) + previous2_;
        if (static_cast< long long >(value) == sum) {
          ++matches_;
        }
      }

      previous1_ = previous2_;
      previous2_ = value;
      ++count_;
    }

    int previous1_;
    int previous2_;
    std::size_t count_;
    std::size_t matches_;
  };

  int processSequence()
  {
    std::unique_ptr< ISeqProperty > property(new SumDuplicateProperty());
    int value = 0;

    while (std::cin >> value && value != 0) {
      (*property)(value);
    }

    if (!std::cin) {
      std::cerr << "Incorrect input" << '\n';
      return 1;
    }

    try {
      std::cout << (*property)() << '\n';
    } catch (const std::runtime_error &) {
      std::cerr << "Not enough data" << '\n';
      return 2;
    }

    return 0;
  }
}

int main()
{
  return hounnou::processSequence();
}
