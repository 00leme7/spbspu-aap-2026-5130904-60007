#include "../common/ellipse.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "composite-shape.hpp"
#include "poly-composite-shape.hpp"

#include <iostream>
#include <cstddef>
#include <exception>

namespace tsvetkov
{
  double areasum(const CompositeShape& shapes);
  rectangle_t genframe(const CompositeShape& shapes);
  void scaleFromPoint(CompositeShape& shapes, point_t center, double coef);
  void printShapes(const CompositeShape& shapes);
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
  constexpr tsvetkov::point_t a_center{-6.0, -3.0};
  constexpr tsvetkov::point_t b_center{-3.0, -4.0};
  constexpr tsvetkov::point_t c_center{-5.0, -6.0};
  constexpr double side = 2.0;
  constexpr double radius = 1.0;

  try
  {
    const tsvetkov::Rectangle rec{rect_center, rect_width, rect_height};
    const tsvetkov::Diamond dia{diamond_center, diamond_xdiag, diamond_ydiag};
    const tsvetkov::Ellipse ell{ellipse_center, ellipse_radius_x, ellipse_radius_y};
    const tsvetkov::Rectangle a{a_center, side, side};
    const tsvetkov::Ellipse b{b_center, radius, radius};
    const tsvetkov::Diamond c{c_center, side, side};
    const tsvetkov::Rectangle d{c_center, side, side};

    tsvetkov::PolyCompositeShape inner;
    inner.append(c);
    inner.append(d);

    tsvetkov::PolyCompositeShape group;
    group.append(a);
    group.append(b);
    const tsvetkov::Shape& inner_shape = inner;
    group.append(inner_shape);

    tsvetkov::CompositeShape shapes;
    shapes.append(rec);
    shapes.append(dia);
    shapes.append(ell);
    const tsvetkov::Shape& group_shape = group;
    shapes.append(group_shape);

    tsvetkov::printShapes(shapes);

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

    tsvetkov::scaleFromPoint(shapes, scale_center, coef);
    tsvetkov::printShapes(shapes);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Ошибка: " << e.what() << "\n";
    return 2;
  }

  return 0;
}

double tsvetkov::areasum(const CompositeShape& shapes)
{
  double s = 0;
  for (std::size_t i = 0; i < shapes.size(); i++)
  {
    s += shapes.at(i).getArea();
  }
  return s;
}

tsvetkov::rectangle_t tsvetkov::genframe(const CompositeShape& shapes)
{
  rectangle_t frame = shapes.first().getFrameRect();
  for (std::size_t i = 1; i < shapes.size(); i++)
  {
    frame = uniteFrames(frame, shapes.at(i).getFrameRect());
  }
  return frame;
}

void tsvetkov::scaleFromPoint(CompositeShape& shapes, point_t center, double coef)
{
  for (std::size_t i = 0; i < shapes.size(); i++)
  {
    scaleFromPoint(shapes.at(i), center, coef);
  }
}

void tsvetkov::printShapes(const CompositeShape& shapes)
{
  for (std::size_t i = 0; i < shapes.size(); i++)
  {
    std::cout << shapes.at(i).getArea() << "\n";
    printRect(shapes.at(i).getFrameRect());
  }
  std::cout << areasum(shapes) << "\n";
  printRect(genframe(shapes));
}
