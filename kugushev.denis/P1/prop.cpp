#include "prop.hpp"

void kugushev::Prop::operator()(int current)
{
  next(current);
}

std::size_t kugushev::Prop::operator()() const
{
  return result();
}
