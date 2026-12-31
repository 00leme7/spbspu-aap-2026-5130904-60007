#ifndef POLY_COMPOSITE_SHAPE_HPP
#define POLY_COMPOSITE_SHAPE_HPP

#include "composite-shape.hpp"

namespace shibaev {
  class PolyCompositeShape: public CompositeShape, public Shape {
  public:
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    PolyCompositeShape* clone() const override;
  };
}

#endif
