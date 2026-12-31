#include <cstddef>
#include <exception>
#include <iostream>

#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape-utils.hpp"
#include "../common/square.hpp"

namespace {
  void printFrame(const rectangle_t& r)
  {
    std::cout << "width=" << r.width << " height=" << r.height;
    std::cout << " pos=(" << r.pos.x << ", " << r.pos.y << ")\n";
  }

  void report(Shape* const* const shapes, std::size_t n)
  {
    double sum{0.0};
    for (std::size_t i{0}; i < n; ++i) {
      const double area{shapes[i]->getArea()};
      sum += area;
      std::cout << "Shape " << i + 1 << ": area = " << area << ", frame: ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "Total area = " << sum << "\n";
    std::cout << "Total frame: ";
    printFrame(totalFrame(shapes, n));
  }
}

int main()
{
  try {
    const double rect_width{4.0};
    const double rect_height{2.0};
    const point_t rect_center{0.0, 0.0};
    const double sq1_side{3.0};
    const point_t sq1_center{5.0, 1.0};
    const double sq2_side{2.0};
    const point_t sq2_corner{-4.0, -3.0};
    const double ring1_outer{3.0};
    const double ring1_inner{1.0};
    const point_t ring1_center{2.0, -5.0};
    const double ring2_outer{2.0};
    const double ring2_inner{1.5};
    const point_t ring2_center{-6.0, 4.0};

    Rectangle rect(rect_width, rect_height, rect_center);
    Square sq1(sq1_side, sq1_center);
    Square sq2{Square::fromCorner(sq2_side, sq2_corner)};
    Ring ring1(ring1_outer, ring1_inner, ring1_center);
    Ring ring2(ring2_outer, ring2_inner, ring2_center);
    Shape* const shapes[]{&rect, &sq1, &sq2, &ring1, &ring2};
    const std::size_t shapes_count{sizeof(shapes) / sizeof(shapes[0])};

    std::cout << "Before scaling:\n";
    report(shapes, shapes_count);

    point_t p{};
    double k{};
    if (!(std::cin >> p.x >> p.y >> k)) {
      std::cerr << "Unexpected input\n";
      return 1;
    }
    if (k <= 0.0) {
      std::cerr << "Scale factor must be positive\n";
      return 1;
    }

    for (Shape* const shape : shapes) {
      isoScale(shape, p, k);
    }
    std::cout << "After scaling:\n";
    report(shapes, shapes_count);
  } catch (const std::exception& e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}
