#include "shape-utils.hpp"
#include <algorithm>
#include <iostream>

namespace
{
  constexpr double half = 0.5;
}

void tsvetkov::printRect(const rectangle_t& rect)
{
  std::cout << "Высота:" << rect.height << "\n";
  std::cout << "Ширина:" << rect.width << "\n";
  std::cout << "Координаты центра:" << rect.pos.x << " " << rect.pos.y << "\n";
}

tsvetkov::rectangle_t tsvetkov::uniteFrames(const rectangle_t& lhs, const rectangle_t& rhs)
{
  const double left = std::min(lhs.pos.x - lhs.width * half, rhs.pos.x - rhs.width * half);
  const double bottom = std::min(lhs.pos.y - lhs.height * half, rhs.pos.y - rhs.height * half);
  const double right = std::max(lhs.pos.x + lhs.width * half, rhs.pos.x + rhs.width * half);
  const double top = std::max(lhs.pos.y + lhs.height * half, rhs.pos.y + rhs.height * half);
  const point_t center{(left + right) * half, (bottom + top) * half};
  return {right - left, top - bottom, center};
}

void tsvetkov::scaleFromPoint(Shape& shape, point_t center, double coef)
{
  const point_t before = shape.getFrameRect().pos;
  shape.move(center);
  const point_t moved = shape.getFrameRect().pos;
  shape.scale(coef);
  shape.move((before.x - moved.x) * coef, (before.y - moved.y) * coef);
}
