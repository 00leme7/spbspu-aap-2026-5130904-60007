#include <iostream>
#include <cstddef>
#include <new>
#include "../common/triangle.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"

namespace sapozhkov
{
  void scaleAll(Shape** shapes, size_t n, point_t p, double k);
  void printInfo(Shape** shapes, size_t n);
  void destroy(Shape** shapes, size_t n);
}

int main()
{
  const size_t count = 3;
  const sapozhkov::point_t leftBottom{0.0, 0.0};
  const sapozhkov::point_t rightTop{4.0, 2.0};
  const sapozhkov::point_t a{-2.0, -2.0};
  const sapozhkov::point_t b{0.0, 4.0};
  const sapozhkov::point_t c{5.0, 0.0};
  const sapozhkov::point_t center{4.0, 4.0};
  const double rx = 2.0;
  const double ry = 3.0;

  sapozhkov::Shape* shapes[count] = {};
  try
  {
    shapes[0] = new sapozhkov::Rectangle(leftBottom, rightTop);
    shapes[1] = new sapozhkov::Triangle(a, b, c);
    shapes[2] = new sapozhkov::Ellipse(center, rx, ry);
  }
  catch (const std::bad_alloc&)
  {
    sapozhkov::destroy(shapes, count);
    std::cerr << "Error: not enough memory\n";
    return 1;
  }

  std::cout << "before scaling:\n";
  sapozhkov::printInfo(shapes, count);

  double x = 0.0;
  double y = 0.0;
  double k = 0.0;
  std::cout << "enter point and coefficient (x y k): ";
  if (!(std::cin >> x >> y >> k) || k <= 0)
  {
    std::cerr << "Error: invalid scaling parameters\n";
    sapozhkov::destroy(shapes, count);
    return 1;
  }

  sapozhkov::scaleAll(shapes, count, {x, y}, k);
  std::cout << "after scaling:\n";
  sapozhkov::printInfo(shapes, count);

  sapozhkov::destroy(shapes, count);
  return 0;
}

void sapozhkov::scaleAll(Shape** shapes, size_t n, point_t p, double k)
{
  for (size_t i = 0; i < n; ++i)
  {
    scaleFrom(*shapes[i], p, k);
  }
}

void sapozhkov::printInfo(Shape** shapes, size_t n)
{
  rectangle_t all = shapes[0]->getFrameRect();
  double total = 0.0;
  for (size_t i = 0; i < n; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    total += shapes[i]->getArea();
    all = unite(all, frame);
    std::cout << "shape " << i << ": area " << shapes[i]->getArea() << ", frame ";
    printFrame(std::cout, frame);
  }
  std::cout << "total area: " << total << "\ntotal frame ";
  printFrame(std::cout, all);
}

void sapozhkov::destroy(Shape** shapes, size_t n)
{
  for (size_t i = 0; i < n; ++i)
  {
    delete shapes[i];
  }
}
