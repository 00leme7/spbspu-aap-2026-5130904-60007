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

  const rectangle_t firstFrame = shapes_[0]->getFrameRect();

  double minX = firstFrame.pos.x - firstFrame.width / divider;
  double maxX = firstFrame.pos.x + firstFrame.width / divider;
  double minY = firstFrame.pos.y - firstFrame.height / divider;
  double maxY = firstFrame.pos.y + firstFrame.height / divider;

  for (std::size_t i = 1; i < size_; ++i) {
    const rectangle_t frame = shapes_[i]->getFrameRect();

    const double left = frame.pos.x - frame.width / divider;
    const double right = frame.pos.x + frame.width / divider;
    const double bottom = frame.pos.y - frame.height / divider;
    const double top = frame.pos.y + frame.height / divider;

    if (left < minX) {
      minX = left;
    }

    if (right > maxX) {
      maxX = right;
    }

    if (bottom < minY) {
      minY = bottom;
    }

    if (top > maxY) {
      maxY = top;
    }
  }

  return {maxX - minX, maxY - minY, {(minX + maxX) / divider, (minY + maxY) / divider}};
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
    const rectangle_t childFrame = shapes_[i]->getFrameRect();

    const double dx = (factor - one) * (childFrame.pos.x - frame.pos.x);
    const double dy = (factor - one) * (childFrame.pos.y - frame.pos.y);

    shapes_[i]->move(dx, dy);
    shapes_[i]->scale(factor);
  }
}

Shape* PolymorphicComposite::clone() const
{
  return new PolymorphicComposite(*this);
}
