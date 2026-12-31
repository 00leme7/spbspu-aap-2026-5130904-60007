#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP
#include "shape.hpp"
#include <ostream>

namespace sapozhkov
{
  rectangle_t unite(rectangle_t a, rectangle_t b);
  void scaleFrom(Shape& shape, point_t p, double k);
  void printFrame(std::ostream& out, rectangle_t r);
}

#endif
