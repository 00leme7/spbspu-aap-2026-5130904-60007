#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace baskakov {
  struct SeqCounter {
    SeqCounter();
    void operator()(int next);
    std::size_t operator()() const;
  private:
    std::size_t count_;
  };

  struct ISeqProperty {
    std::size_t operator()() const;
    void operator()(int i);
    virtual ~ISeqProperty() = default;
  private:
    virtual std::size_t result() const = 0;
    virtual void next(int i) = 0;
  };

  struct LocMin final: ISeqProperty {
    LocMin();
  private:
    static constexpr std::size_t window = 3;
    SeqCounter counter_;
    int prev_;
    int curr_;
    std::size_t min_count_;

    std::size_t result() const override;
    void next(int next) override;
  };
}

baskakov::SeqCounter::SeqCounter():
  count_(0)
{}

void baskakov::SeqCounter::operator()(int)
{
  ++count_;
}

std::size_t baskakov::SeqCounter::operator()() const
{
  return count_;
}

std::size_t baskakov::ISeqProperty::operator()() const
{
  return result();
}

void baskakov::ISeqProperty::operator()(int i)
{
  next(i);
}

baskakov::LocMin::LocMin():
  counter_(),
  prev_(0),
  curr_(0),
  min_count_(0)
{}

void baskakov::LocMin::next(int next)
{
  counter_(next);
  if (counter_() >= window) {
    if (curr_ < next && curr_ < prev_) {
      ++min_count_;
    }
  }
  prev_ = curr_;
  curr_ = next;
}

std::size_t baskakov::LocMin::result() const
{
  if (counter_() == 0) {
    throw std::logic_error("No data");
  }
  return min_count_;
}

int main()
{
  constexpr std::size_t props_count = 1;
  baskakov::ISeqProperty* props[props_count] = {nullptr};
  int exit_code = 0;

  try {
    props[0] = new baskakov::LocMin();
    baskakov::ISeqProperty& loc_min = *(props[0]);

    int next = 0;
    while (std::cin >> next && next != 0) {
      loc_min(next);
    }

    if (!std::cin) {
      std::cerr << "Invalid input\n";
      exit_code = 1;
    } else {
      try {
        std::cout << loc_min() << "\n";
      } catch (const std::logic_error&) {
        std::cerr << "No data\n";
        exit_code = 2;
      }
    }
  } catch (...) {
    std::cerr << "Error\n";
    exit_code = 1;
  }

  for (std::size_t i = 0; i < props_count; ++i) {
    delete props[i];
  }
  return exit_code;
}
