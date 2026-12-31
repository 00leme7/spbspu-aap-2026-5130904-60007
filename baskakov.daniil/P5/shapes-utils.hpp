#ifndef SHAPES_UTILS_HPP
#define SHAPES_UTILS_HPP

#include <cstddef>
#include <ostream>

#include "base-types.hpp"
#include "shape.hpp"

namespace geom {
  void scaleShapes(Shape * const * shapes, std::size_t count, const point_t & center, double factor);
  double getTotalArea(const Shape * const * shapes, std::size_t count);
  rectangle_t getTotalFrameRect(const Shape * const * shapes, std::size_t count);
  void printShapesInfo(std::ostream & out, const Shape * const * shapes, std::size_t count);
  void freeShapes(Shape * const * shapes, std::size_t count);
}

#endif
