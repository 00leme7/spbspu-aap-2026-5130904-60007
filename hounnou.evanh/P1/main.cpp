#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace hounnou
{
  class SumDuplicateCounter
  {
  public:
    SumDuplicateCounter():
      previous1_(0),
      previous2_(0),
      count_(0),
      matches_(0)
    {}

    void operator()(int value)
    {
      if (count_ >= 2)
      {
        const long long sum = static_cast<long long>(previous1_) + previous2_;
        if (static_cast<long long>(value) == sum)
        {
          ++matches_;
        }
      }

      previous1_ = previous2_;
      previous2_ = value;
      ++count_;
    }

    std::size_t operator()() const
    {
      if (count_ < 3)
      {
        throw std::runtime_error("Not enough data");
      }

      return matches_;
    }

  private:
    int previous1_;
    int previous2_;
    std::size_t count_;
    std::size_t matches_;
  };

  int processSequence()
  {
    SumDuplicateCounter counter;
    int value = 0;

    while (std::cin >> value && value != 0)
    {
      counter(value);
    }

    if (!std::cin)
    {
      std::cerr << "Incorrect input" << '\n';
      return 1;
    }

    try
    {
      std::cout << counter() << '\n';
    }
    catch (const std::runtime_error &)
    {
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
