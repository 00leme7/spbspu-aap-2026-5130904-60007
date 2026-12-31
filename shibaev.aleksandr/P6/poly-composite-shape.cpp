#include "poly-composite-shape.hpp"
#include "composite-geometry.hpp"

namespace shibaev {
  double PolyCompositeShape::getArea() const
  {
    return sumArea(*this);
  }

  rectangle_t PolyCompositeShape::getFrameRect() const
  {
    return generalFrameRect(*this);
  }

  void PolyCompositeShape::move(point_t pos)
  {
    const point_t center = getFrameRect().pos;
    move(pos.x - center.x, pos.y - center.y);
  }

  void PolyCompositeShape::move(double dx, double dy)
  {
    moveShapes(*this, dx, dy);
  }

  void PolyCompositeShape::scale(double factor)
  {
    scaleShapes(*this, getFrameRect().pos, factor);
  }

  PolyCompositeShape* PolyCompositeShape::clone() const
  {
    return new PolyCompositeShape(*this);
  }
}
