#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace tsvetkov
{
  void printRect(const rectangle_t& rect);
  rectangle_t uniteFrames(const rectangle_t& lhs, const rectangle_t& rhs);
  void scaleFromPoint(Shape& shape, point_t center, double coef);
}

#endif
