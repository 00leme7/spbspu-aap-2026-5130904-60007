#include "poly-composite-shape.hpp"
#include <stdexcept>
#include "../common/shape-utils.hpp"

double tsvetkov::PolyCompositeShape::getArea() const
{
  double area = 0;
  for (std::size_t i = 0; i < size(); i++)
  {
    area += get(i).getArea();
  }
  return area;
}

tsvetkov::rectangle_t tsvetkov::PolyCompositeShape::getFrameRect() const
{
  if (empty())
  {
    throw std::logic_error("Составная фигура пуста");
  }
  rectangle_t frame = get(0).getFrameRect();
  for (std::size_t i = 1; i < size(); i++)
  {
    frame = uniteFrames(frame, get(i).getFrameRect());
  }
  return frame;
}

void tsvetkov::PolyCompositeShape::move(point_t point)
{
  const point_t center = getFrameRect().pos;
  move(point.x - center.x, point.y - center.y);
}

void tsvetkov::PolyCompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size(); i++)
  {
    get(i).move(dx, dy);
  }
}

void tsvetkov::PolyCompositeShape::scale(double factor)
{
  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < size(); i++)
  {
    scaleFromPoint(get(i), center, factor);
  }
}

tsvetkov::Shape* tsvetkov::PolyCompositeShape::clone() const
{
  return new PolyCompositeShape(*this);
}
