#include <cstddef>
#include <exception>
#include <iostream>

#include "base-types.hpp"
#include "diamond.hpp"
#include "ellipse.hpp"
#include "rectangle.hpp"
#include "shape.hpp"
#include "shapes-utils.hpp"

int main()
{
  constexpr std::size_t shapes_count = 3;
  geom::Shape * shapes[shapes_count] = {nullptr, nullptr, nullptr};

  try {
    constexpr double rect_x = 1.0;
    constexpr double rect_y = 2.0;
    constexpr double rect_width = 4.0;
    constexpr double rect_height = 6.0;

    constexpr double diamond_x = -2.0;
    constexpr double diamond_y = 4.0;
    constexpr double diamond_diag_x = 6.0;
    constexpr double diamond_diag_y = 4.0;

    constexpr double ellipse_x = 0.0;
    constexpr double ellipse_y = -3.0;
    constexpr double ellipse_radius_x = 5.0;
    constexpr double ellipse_radius_y = 2.0;

    shapes[0] = new geom::Rectangle({rect_x, rect_y}, rect_width, rect_height);
    shapes[1] = new geom::Diamond({diamond_x, diamond_y}, diamond_diag_x, diamond_diag_y);
    shapes[2] = new geom::Ellipse({ellipse_x, ellipse_y}, ellipse_radius_x, ellipse_radius_y);

    std::cout << "Before scaling:\n";
    geom::printShapesInfo(std::cout, shapes, shapes_count);

    double scale_x = 0.0;
    double scale_y = 0.0;
    double factor = 0.0;
    if (!(std::cin >> scale_x >> scale_y >> factor)) {
      std::cerr << "Error: invalid input\n";
      geom::freeShapes(shapes, shapes_count);
      return 1;
    }

    if (factor <= 0.0) {
      std::cerr << "Error: scale factor must be positive\n";
      geom::freeShapes(shapes, shapes_count);
      return 1;
    }

    const geom::point_t scale_center = {scale_x, scale_y};
    geom::scaleShapes(shapes, shapes_count, scale_center, factor);

    std::cout << "After scaling:\n";
    geom::printShapesInfo(std::cout, shapes, shapes_count);
  } catch (const std::exception & err) {
    std::cerr << err.what() << "\n";
    geom::freeShapes(shapes, shapes_count);
    return 2;
  }

  geom::freeShapes(shapes, shapes_count);
  return 0;
}
