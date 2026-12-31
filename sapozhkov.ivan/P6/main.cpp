#include <iostream>
#include <cstddef>
#include <new>
#include <utility>
#include "../common/triangle.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "composite-shape.hpp"
#include "poly-composite-shape.hpp"

namespace sapozhkov
{
  void scaleAll(CompositeShape& shapes, point_t p, double k);
  void printInfo(const CompositeShape& shapes);
  CompositeShape makeShapes();
}

int main()
{
  sapozhkov::CompositeShape shapes;
  try
  {
    shapes = sapozhkov::makeShapes();
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Error: not enough memory\n";
    return 1;
  }

  std::cout << "before scaling:\n";
  sapozhkov::printInfo(shapes);

  double x = 0.0;
  double y = 0.0;
  double k = 0.0;
  std::cout << "enter point and coefficient (x y k): ";
  if (!(std::cin >> x >> y >> k) || k <= 0)
  {
    std::cerr << "Error: invalid scaling parameters\n";
    return 1;
  }

  sapozhkov::scaleAll(shapes, {x, y}, k);
  std::cout << "after scaling:\n";
  sapozhkov::printInfo(shapes);
  return 0;
}

sapozhkov::CompositeShape sapozhkov::makeShapes()
{
  const point_t leftBottom{0.0, 0.0};
  const point_t rightTop{4.0, 2.0};
  const point_t a{-2.0, -2.0};
  const point_t b{0.0, 4.0};
  const point_t c{5.0, 0.0};
  const point_t center{4.0, 4.0};
  const double rx = 2.0;
  const double ry = 3.0;
  const point_t innerLeftBottom{6.0, -2.0};
  const point_t innerRightTop{8.0, -1.0};
  const point_t innerCenter{7.0, 1.0};
  const double innerRadius = 1.0;
  const point_t groupA{-4.0, 3.0};
  const point_t groupB{-3.0, 5.0};
  const point_t groupC{-2.0, 3.0};

  PolyCompositeShape inner;
  inner.append(new Rectangle(innerLeftBottom, innerRightTop));
  inner.append(new Ellipse(innerCenter, innerRadius, innerRadius));

  CompositeShape group_shapes;
  group_shapes.append(new Triangle(groupA, groupB, groupC));
  group_shapes.append(new PolyCompositeShape(std::move(inner)));

  CompositeShape shapes;
  shapes.append(new Rectangle(leftBottom, rightTop));
  shapes.append(new Ellipse(center, rx, ry));
  shapes.add(1, new Triangle(a, b, c));
  Shape* const group = new PolyCompositeShape(std::move(group_shapes));
  shapes.merge(group);
  shapes.merge(group);
  return shapes;
}

void sapozhkov::scaleAll(CompositeShape& shapes, point_t p, double k)
{
  for (size_t i = 0; i < shapes.size(); ++i)
  {
    scaleFrom(shapes.get(i), p, k);
  }
}

void sapozhkov::printInfo(const CompositeShape& shapes)
{
  rectangle_t all = shapes.first().getFrameRect();
  double total = 0.0;
  for (size_t i = 0; i < shapes.size(); ++i)
  {
    const rectangle_t frame = shapes.get(i).getFrameRect();
    total += shapes.get(i).getArea();
    all = unite(all, frame);
    std::cout << "shape " << i << ": area " << shapes.get(i).getArea() << ", frame ";
    printFrame(std::cout, frame);
  }
  std::cout << "total area: " << total << "\ntotal frame ";
  printFrame(std::cout, all);
}
