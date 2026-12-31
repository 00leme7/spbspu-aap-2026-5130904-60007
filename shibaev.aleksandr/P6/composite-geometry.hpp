#ifndef COMPOSITE_GEOMETRY_HPP
#define COMPOSITE_GEOMETRY_HPP

#include "composite-shape.hpp"

namespace shibaev {
  double sumArea(const CompositeShape& shapes);
  rectangle_t generalFrameRect(const CompositeShape& shapes);
  void moveShapes(CompositeShape& shapes, double dx, double dy);
  void scaleShapes(CompositeShape& shapes, point_t center, double factor);
}

#endif
