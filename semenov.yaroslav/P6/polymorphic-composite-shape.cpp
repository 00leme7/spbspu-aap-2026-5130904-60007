#include "polymorphic-composite-shape.hpp"
#include "../common/scaling-demo.hpp"

#include <stdexcept>

namespace semenov
{
  Shape* PolymorphicCompositeShape::clone() const
  {
    return new PolymorphicCompositeShape(*this);
  }

  double PolymorphicCompositeShape::getArea() const
  {
    double sum = 0;
    for (std::size_t i = 0; i < size(); ++i)
    {
      sum += get(i).getArea();
    }
    return sum;
  }

  rectangle_t PolymorphicCompositeShape::getFrameRect() const
  {
    if (empty())
    {
      return {};
    }
    Bounds bounds = getBounds(first().getFrameRect());
    for (std::size_t i = 1; i < size(); ++i)
    {
      const Bounds current = getBounds(get(i).getFrameRect());
      bounds.left = std::min(bounds.left, current.left);
      bounds.right = std::max(bounds.right, current.right);
      bounds.bottom = std::min(bounds.bottom, current.bottom);
      bounds.top = std::max(bounds.top, current.top);
    }
    return {bounds.right - bounds.left, bounds.top - bounds.bottom,
        {bounds.left / 2 + bounds.right / 2, bounds.bottom / 2 + bounds.top / 2}};
  }

  void PolymorphicCompositeShape::move(point_t pos)
  {
    const point_t center = getFrameRect().pos;
    move(pos.x - center.x, pos.y - center.y);
  }

  void PolymorphicCompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size(); ++i)
    {
      if (firstOccurrence(i))
      {
        get(i).move(dx, dy);
      }
    }
  }

  void PolymorphicCompositeShape::scale(double factor)
  {
    const point_t center = getFrameRect().pos;
    if (!validScale(center, factor))
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    for (std::size_t i = 0; i < size(); ++i)
    {
      if (firstOccurrence(i))
      {
        scaleFigure(get(i), center, factor);
      }
    }
  }

  bool PolymorphicCompositeShape::firstOccurrence(std::size_t index) const noexcept
  {
    for (std::size_t i = 0; i < index; ++i)
    {
      if (&get(i) == &get(index))
      {
        return false;
      }
    }
    return true;
  }
}
