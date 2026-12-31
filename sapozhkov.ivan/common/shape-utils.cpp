#include "shape-utils.hpp"
#include <algorithm>

sapozhkov::rectangle_t sapozhkov::unite(rectangle_t a, rectangle_t b)
{
  const double minX = std::min(a.pos.x - a.width / 2, b.pos.x - b.width / 2);
  const double maxX = std::max(a.pos.x + a.width / 2, b.pos.x + b.width / 2);
  const double minY = std::min(a.pos.y - a.height / 2, b.pos.y - b.height / 2);
  const double maxY = std::max(a.pos.y + a.height / 2, b.pos.y + b.height / 2);
  return {maxX - minX, maxY - minY, {(minX + maxX) / 2, (minY + maxY) / 2}};
}

void sapozhkov::scaleFrom(Shape& shape, point_t p, double k)
{
  const point_t before = shape.getFrameRect().pos;
  shape.move(p);
  const point_t after = shape.getFrameRect().pos;
  const point_t vec = {after.x - before.x, after.y - before.y};
  shape.scale(k);
  shape.move(-vec.x * k, -vec.y * k);
}

void sapozhkov::printFrame(std::ostream& out, rectangle_t r)
{
  out << "w=" << r.width << " h=" << r.height;
  out << " center=(" << r.pos.x << ", " << r.pos.y << ")\n";
}
