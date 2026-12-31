#ifndef POLYMORPHIC_COMPOSITE_SHAPE_HPP
#define POLYMORPHIC_COMPOSITE_SHAPE_HPP

#include "composite-shape.hpp"

namespace semenov
{
  class PolymorphicCompositeShape final: public CompositeShape, public Shape
  {
  public:
    using CompositeShape::merge;
    using CompositeShape::mergeAt;
    using CompositeShape::premerge;

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    bool firstOccurrence(std::size_t index) const noexcept;
  };
}

#endif
