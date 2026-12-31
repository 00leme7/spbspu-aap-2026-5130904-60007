#include "../common/ellipse.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"

#include <iostream>
#include <cstddef>

namespace tsvetkov
{
  double areasum(const Shape* const* shapes, std::size_t n);
  rectangle_t genframe(const Shape* const* shapes, std::size_t n);
  void scaleFromPoint(Shape* const* shapes, std::size_t n, point_t center, double coef);
}

int main()
{
  constexpr tsvetkov::point_t rect_center{1.0, 2.0};
  constexpr double rect_width = 6.0;
  constexpr double rect_height = 3.0;
  constexpr tsvetkov::point_t diamond_center{-2.0, 4.0};
  constexpr double diamond_xdiag = 4.0;
  constexpr double diamond_ydiag = 2.0;
  constexpr tsvetkov::point_t ellipse_center{5.0, -1.0};
  constexpr double ellipse_radius_x = 3.0;
  constexpr double ellipse_radius_y = 1.5;

  tsvetkov::Rectangle rec{rect_center, rect_width, rect_height};
  tsvetkov::Diamond dia{diamond_center, diamond_xdiag, diamond_ydiag};
  tsvetkov::Ellipse ell{ellipse_center, ellipse_radius_x, ellipse_radius_y};

  constexpr std::size_t n = 3;
  tsvetkov::Shape* shapes[n]{&rec, &dia, &ell};

  for (std::size_t i = 0; i < n; i++)
  {
    const double area = shapes[i]->getArea();
    std::cout << area << "\n";
    const tsvetkov::rectangle_t rectan = shapes[i]->getFrameRect();
    tsvetkov::printRect(rectan);
  }

  double arsum = tsvetkov::areasum(shapes, n);
  std::cout << arsum << "\n";
  tsvetkov::printRect(tsvetkov::genframe(shapes, n));

  tsvetkov::point_t scale_center = {};
  double coef = 0;

  if (!(std::cin >> scale_center.x) || !(std::cin >> scale_center.y))
  {
    std::cerr << "Неправильно задана точка!" << "\n";
    return 1;
  }
  if (!(std::cin >> coef))
  {
    std::cerr << "Неправильно задан коэффициент!" << "\n";
    return 1;
  }
  if (coef <= 0)
  {
    std::cerr << "Коэффициент должен быть больше нуля!" << "\n";
    return 1;
  }

  tsvetkov::scaleFromPoint(shapes, n, scale_center, coef);

  for (std::size_t i = 0; i < n; i++)
  {
    const double area = shapes[i]->getArea();
    std::cout << area << "\n";
    const tsvetkov::rectangle_t rectan = shapes[i]->getFrameRect();
    tsvetkov::printRect(rectan);
  }

  arsum = tsvetkov::areasum(shapes, n);
  std::cout << arsum << "\n";
  tsvetkov::printRect(tsvetkov::genframe(shapes, n));

  return 0;
}

double tsvetkov::areasum(const Shape* const* shapes, std::size_t n)
{
  double s = 0;
  for (std::size_t i = 0; i < n; i++)
  {
    const double ar = shapes[i]->getArea();
    s += ar;
  }
  return s;
}

tsvetkov::rectangle_t tsvetkov::genframe(const Shape* const* shapes, std::size_t n)
{
  rectangle_t frame = shapes[0]->getFrameRect();
  for (std::size_t i = 1; i < n; i++)
  {
    frame = uniteFrames(frame, shapes[i]->getFrameRect());
  }
  return frame;
}

void tsvetkov::scaleFromPoint(Shape* const* shapes, std::size_t n, point_t center, double coef)
{
  for (std::size_t i = 0; i < n; i++)
  {
    scaleFromPoint(*shapes[i], center, coef);
  }
}
