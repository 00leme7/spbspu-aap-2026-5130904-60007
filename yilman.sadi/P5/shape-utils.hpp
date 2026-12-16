#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP
#include <cstddef>
#include <iosfwd>
#include "base-types.hpp"
#include "shape.hpp"

namespace yilman {
  double getTotalArea(const Shape *const *shapes, std::size_t size);
  rectangle_t getTotalFrameRect(const Shape *const *shapes, std::size_t size);
  void scaleShapes(Shape *const *shapes, std::size_t size, const point_t &center, double factor);
  void printFrameRect(std::ostream &out, const rectangle_t &frame);
  void printShapes(std::ostream &out, const Shape *const *shapes, std::size_t size);
}

#endif
