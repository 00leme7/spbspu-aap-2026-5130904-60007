#include "run.hpp"
#include <stdexcept>

kugushev::Run::Run():
  run_(0),
  max_run_(0)
{}

void kugushev::Run::next(int current)
{
  if (current % 2 != 0)
  {
    run_ = 0;
    return;
  }

  if (run_ + 1 < run_)
  {
    throw std::runtime_error("Too many numbers");
  }

  ++run_;
  if (run_ > max_run_)
  {
    max_run_ = run_;
  }
}

std::size_t kugushev::Run::result() const
{
  return max_run_;
}
