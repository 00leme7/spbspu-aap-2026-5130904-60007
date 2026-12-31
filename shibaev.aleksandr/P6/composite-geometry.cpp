#include "composite-geometry.hpp"

#include <algorithm>
#include <memory>
#include <stdexcept>

namespace shibaev {
  namespace {
    std::size_t countLeaves(CompositeShape& shapes)
    {
      std::size_t count = 0;
      for (std::size_t i = 0; i < shapes.size(); ++i) {
        auto* const group = dynamic_cast< CompositeShape* >(&shapes.at(i));
        count += group ? countLeaves(*group) : 1;
      }
      return count;
    }

    void collectLeaves(CompositeShape& shapes, Shape** const leaves, std::size_t& count)
    {
      for (std::size_t i = 0; i < shapes.size(); ++i) {
        Shape& shape = shapes.at(i);
        auto* const group = dynamic_cast< CompositeShape* >(&shape);
        if (group) {
          collectLeaves(*group, leaves, count);
        } else if (std::find(leaves, leaves + count, &shape) == leaves + count) {
          leaves[count++] = &shape;
        }
      }
    }

    template< typename Transform >
    void transformShapes(CompositeShape& shapes, const Transform& transform)
    {
      const auto leaves = std::make_unique< Shape*[] >(countLeaves(shapes));
      std::size_t count = 0;
      collectLeaves(shapes, leaves.get(), count);
      for (std::size_t i = 0; i < count; ++i) {
        transform(*leaves[i]);
      }
    }
  }

  double sumArea(const CompositeShape& shapes)
  {
    double sum = 0;
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      sum += shapes.at(i).getArea();
    }
    return sum;
  }

  void moveShapes(CompositeShape& shapes, double dx, double dy)
  {
    transformShapes(shapes,
        [dx, dy](Shape& shape)
        {
          shape.move(dx, dy);
        });
  }

  void scaleShapes(CompositeShape& shapes, point_t center, double factor)
  {
    if (factor <= 0) {
      throw std::invalid_argument("Scale factor must be positive");
    }

    transformShapes(shapes,
        [center, factor](Shape& shape)
        {
          const point_t old_center = shape.getFrameRect().pos;
          const point_t new_center
              = {center.x + (old_center.x - center.x) * factor, center.y + (old_center.y - center.y) * factor};
          shape.scale(factor);
          shape.move(new_center);
        });
  }
}

shibaev::rectangle_t shibaev::generalFrameRect(const CompositeShape& shapes)
{
  if (shapes.empty()) {
    return {};
  }
  rectangle_t frame = shapes.first().getFrameRect();

  double left = frame.pos.x - frame.width / 2;
  double right = frame.pos.x + frame.width / 2;
  double bottom = frame.pos.y - frame.height / 2;
  double top = frame.pos.y + frame.height / 2;

  for (std::size_t i = 1; i < shapes.size(); ++i) {
    frame = shapes.at(i).getFrameRect();

    const double currentLeft = frame.pos.x - frame.width / 2;
    const double currentRight = frame.pos.x + frame.width / 2;
    const double currentBottom = frame.pos.y - frame.height / 2;
    const double currentTop = frame.pos.y + frame.height / 2;

    if (currentLeft < left) {
      left = currentLeft;
    }
    if (currentRight > right) {
      right = currentRight;
    }
    if (currentBottom < bottom) {
      bottom = currentBottom;
    }
    if (currentTop > top) {
      top = currentTop;
    }
  }

  return rectangle_t{right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
}
