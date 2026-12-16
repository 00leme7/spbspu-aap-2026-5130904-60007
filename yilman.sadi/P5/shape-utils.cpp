#include "shape-utils.hpp"
#include <algorithm>
#include <ostream>
#include <stdexcept>

double yilman::getTotalArea(const Shape *const *shapes, std::size_t size)
{
  double total = 0.0;
  for (std::size_t i = 0; i < size; ++i) {
    total += shapes[i]->getArea();
  }
  return total;
}

yilman::rectangle_t yilman::getTotalFrameRect(const Shape *const *shapes, std::size_t size)
{
  if (size == 0) {
    throw std::invalid_argument("No shapes to calculate frame");
  }
  const rectangle_t first = shapes[0]->getFrameRect();
  double left = first.pos.x - first.width / 2;
  double right = first.pos.x + first.width / 2;
  double bottom = first.pos.y - first.height / 2;
  double top = first.pos.y + first.height / 2;
  for (std::size_t i = 1; i < size; ++i) {
    const rectangle_t frame = shapes[i]->getFrameRect();
    left = std::min(left, frame.pos.x - frame.width / 2);
    right = std::max(right, frame.pos.x + frame.width / 2);
    bottom = std::min(bottom, frame.pos.y - frame.height / 2);
    top = std::max(top, frame.pos.y + frame.height / 2);
  }
  return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
}

void yilman::scaleShapes(Shape *const *shapes, std::size_t size, const point_t &center, double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  for (std::size_t i = 0; i < size; ++i) {
    const point_t before = shapes[i]->getFrameRect().pos;
    shapes[i]->move(center);
    const point_t after = shapes[i]->getFrameRect().pos;
    const double dx = (before.x - after.x) * factor;
    const double dy = (before.y - after.y) * factor;
    shapes[i]->scale(factor);
    shapes[i]->move(dx, dy);
  }
}

void yilman::printFrameRect(std::ostream &out, const rectangle_t &frame)
{
  out << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
  out << "width " << frame.width << ", height " << frame.height << "\n";
}

void yilman::printShapes(std::ostream &out, const Shape *const *shapes, std::size_t size)
{
  for (std::size_t i = 0; i < size; ++i) {
    out << "Shape " << i + 1 << " area: " << shapes[i]->getArea() << "\n";
    out << "Shape " << i + 1 << " frame: ";
    printFrameRect(out, shapes[i]->getFrameRect());
  }
  out << "Total area: " << getTotalArea(shapes, size) << "\n";
  out << "Total frame: ";
  printFrameRect(out, getTotalFrameRect(shapes, size));
}
