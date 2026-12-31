#include "polymorphic-shape.hpp"
#include <stdexcept>
#include <unordered_set>
#include "../common/shape-utils.hpp"

namespace {
  template< class Operation >
  void applyOnce(CompositeShape& group, Operation operation)
  {
    std::unordered_set< Shape* > seen;
    for (std::size_t i{0}; i < group.size(); ++i) {
      Shape& item = group.get(i);
      if (seen.insert(&item).second) {
        operation(item);
      }
    }
  }
}

PolymorphicShape* PolymorphicShape::clone() const
{
  return new PolymorphicShape(*this);
}

double PolymorphicShape::getArea() const
{
  return CompositeShape::getArea();
}

rectangle_t PolymorphicShape::getFrameRect() const
{
  return CompositeShape::getFrameRect();
}

void PolymorphicShape::move(const point_t& p)
{
  const point_t center{getFrameRect().pos};
  move(p.x - center.x, p.y - center.y);
}

void PolymorphicShape::move(double dx, double dy)
{
  applyOnce(*this,
      [dx, dy](Shape& item)
      {
        item.move(dx, dy);
      });
}

void PolymorphicShape::scale(double k)
{
  if (!(k > 0.0)) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  const point_t center{getFrameRect().pos};
  applyOnce(*this,
      [center, k](Shape& item)
      {
        isoScale(&item, center, k);
      });
}
