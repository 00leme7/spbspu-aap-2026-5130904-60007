#ifndef POLYMORPHIC_SHAPE_HPP
#define POLYMORPHIC_SHAPE_HPP

#include "composite-shape.hpp"

class PolymorphicShape: public CompositeShape, public Shape {
public:
  PolymorphicShape* clone() const override;
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t& p) override;
  void move(double dx, double dy) override;
  void scale(double k) override;
};

#endif
