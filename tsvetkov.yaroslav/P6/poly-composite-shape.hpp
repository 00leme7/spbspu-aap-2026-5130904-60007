#ifndef POLY_COMPOSITE_SHAPE_HPP
#define POLY_COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"
#include "composite-shape.hpp"

namespace tsvetkov
{
  class PolyCompositeShape: public Shape, public CompositeShape
  {
  public:
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;
  };
}

#endif
