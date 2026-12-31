#include "poly-composite-shape.hpp"
#include <stdexcept>
#include "../common/shape-utils.hpp"

namespace sapozhkov
{
  PolyCompositeShape::PolyCompositeShape(CompositeShape shapes):
    CompositeShape(std::move(shapes))
  {}

  bool PolyCompositeShape::isRepeat(size_t index) const
  {
    for (size_t i = 0; i < index; ++i)
    {
      if (&get(i) == &get(index))
      {
        return true;
      }
    }
    return false;
  }

  double PolyCompositeShape::getArea() const
  {
    double area = 0.0;
    for (size_t i = 0; i < size(); ++i)
    {
      if (!isRepeat(i))
      {
        area += get(i).getArea();
      }
    }
    return area;
  }

  rectangle_t PolyCompositeShape::getFrameRect() const
  {
    if (empty())
    {
      throw std::logic_error("empty composite shape has no frame");
    }
    rectangle_t frame = get(0).getFrameRect();
    for (size_t i = 1; i < size(); ++i)
    {
      frame = unite(frame, get(i).getFrameRect());
    }
    return frame;
  }

  void PolyCompositeShape::move(point_t p)
  {
    if (empty())
    {
      return;
    }
    const point_t center = getFrameRect().pos;
    move(p.x - center.x, p.y - center.y);
  }

  void PolyCompositeShape::move(double dx, double dy)
  {
    for (size_t i = 0; i < size(); ++i)
    {
      if (!isRepeat(i))
      {
        get(i).move(dx, dy);
      }
    }
  }

  void PolyCompositeShape::scale(double k)
  {
    if (empty())
    {
      return;
    }
    const point_t center = getFrameRect().pos;
    for (size_t i = 0; i < size(); ++i)
    {
      if (!isRepeat(i))
      {
        scaleFrom(get(i), center, k);
      }
    }
  }

  Shape* PolyCompositeShape::clone() const
  {
    return new PolyCompositeShape(*this);
  }
}
