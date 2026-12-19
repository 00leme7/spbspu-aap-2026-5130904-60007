#ifndef POLYMORPHIC_COMPOSITE_HPP
#define POLYMORPHIC_COMPOSITE_HPP

#include "composite-shape.hpp"

class PolymorphicComposite: public CompositeShape, public Shape {
public:
  PolymorphicComposite() = default;

  PolymorphicComposite(const PolymorphicComposite& other) = default;

  PolymorphicComposite(PolymorphicComposite&& other) noexcept = default;

  PolymorphicComposite& operator=(const PolymorphicComposite& other) = default;

  PolymorphicComposite& operator=(PolymorphicComposite&& other) noexcept = default;

  double getArea() const override;

  rectangle_t getFrameRect() const override;

  void move(point_t position) override;

  void move(double dx, double dy) override;

  void scale(double factor) override;

  Shape* clone() const override;
};

#endif
