#include "polymorphic-composite.hpp"

#include <cmath>
#include <stdexcept>

namespace {
  constexpr double zero = 0.0;
  constexpr double one = 1.0;
  constexpr double divider = 2.0;
}

double PolymorphicComposite::getArea() const
{
  double area = zero;

  for (std::size_t i = 0; i < size_; ++i) {
    area += shapes_[i]->getArea();
  }

  return area;
}

rectangle_t PolymorphicComposite::getFrameRect() const
{
  if (empty()) {
    throw std::logic_error("Cannot get frame rectangle of an empty composite");
  }

  const rectangle_t first_frame = shapes_[0]->getFrameRect();

  double min_x = first_frame.pos.x - first_frame.width / divider;
  double max_x = first_frame.pos.x + first_frame.width / divider;
  double min_y = first_frame.pos.y - first_frame.height / divider;
  double max_y = first_frame.pos.y + first_frame.height / divider;

  for (std::size_t i = 1; i < size_; ++i) {
    const rectangle_t frame = shapes_[i]->getFrameRect();

    const double left = frame.pos.x - frame.width / divider;
    const double right = frame.pos.x + frame.width / divider;
    const double bottom = frame.pos.y - frame.height / divider;
    const double top = frame.pos.y + frame.height / divider;

    if (left < min_x) {
      min_x = left;
    }

    if (right > max_x) {
      max_x = right;
    }

    if (bottom < min_y) {
      min_y = bottom;
    }

    if (top > max_y) {
      max_y = top;
    }
  }

  return {max_x - min_x, max_y - min_y, {(min_x + max_x) / divider, (min_y + max_y) / divider}};
}

void PolymorphicComposite::move(point_t position)
{
  const rectangle_t frame = getFrameRect();
  move(position.x - frame.pos.x, position.y - frame.pos.y);
}

void PolymorphicComposite::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i) {
    shapes_[i]->move(dx, dy);
  }
}

void PolymorphicComposite::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= zero) {
    throw std::invalid_argument("Invalid scaling factor");
  }

  const rectangle_t frame = getFrameRect();

  for (std::size_t i = 0; i < size_; ++i) {
    const rectangle_t child_frame = shapes_[i]->getFrameRect();

    const double dx = (factor - one) * (child_frame.pos.x - frame.pos.x);
    const double dy = (factor - one) * (child_frame.pos.y - frame.pos.y);

    shapes_[i]->move(dx, dy);
    shapes_[i]->scale(factor);
  }
}

Shape* PolymorphicComposite::clone() const
{
  return new PolymorphicComposite(*this);
}
