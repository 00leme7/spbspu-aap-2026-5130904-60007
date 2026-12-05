#include "ellipse.hpp"

#include <cmath>
#include <stdexcept>

namespace
{
  const double pi = std::acos(-1.0);
  constexpr double diameterFactor = 2.0;
}

geometry::Ellipse::Ellipse(double radiusX, double radiusY, const point_t &center):
  center_(center),
  radiusX_(radiusX),
  radiusY_(radiusY)
{
  if ((radiusX <= 0.0) || (radiusY <= 0.0))
  {
    throw std::invalid_argument("Ellipse: radii must be positive");
  }
}

double geometry::Ellipse::getArea() const
{
  return pi * radiusX_ * radiusY_;
}

geometry::rectangle_t geometry::Ellipse::getFrameRect() const
{
  return {diameterFactor * radiusX_, diameterFactor * radiusY_, center_};
}

void geometry::Ellipse::move(const point_t &p)
{
  center_ = p;
}

void geometry::Ellipse::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void geometry::Ellipse::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Ellipse: scale factor must be positive");
  }
  radiusX_ *= k;
  radiusY_ *= k;
}
