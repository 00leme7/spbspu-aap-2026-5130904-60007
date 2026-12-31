#include "composite-geometry.hpp"
#include "poly-composite-shape.hpp"
#include "../common/diamond.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"

#include <cstddef>
#include <exception>
#include <iostream>
#include <memory>

namespace shibaev {
  void printFrame(const rectangle_t& frame);
  void resultCout(const CompositeShape& shapes);
}

int main()
{
  try {
    constexpr double rectangleWidth = 3.0;
    constexpr double rectangleHeight = 6.0;
    constexpr shibaev::point_t rectanglePosition = {-1.0, 7.0};
    const shibaev::Rectangle rectangle{rectangleWidth, rectangleHeight, rectanglePosition};

    constexpr double diamondDiagonal1 = 5.0;
    constexpr double diamondDiagonal2 = 2.0;
    constexpr shibaev::point_t diamondPosition = {5.0, 8.0};
    const shibaev::Diamond diamond{diamondDiagonal1, diamondDiagonal2, diamondPosition};

    constexpr double ellipseRadiusX = 1.0;
    constexpr double ellipseRadiusY = 4.0;
    constexpr shibaev::point_t ellipsePosition = {2.0, -3.0};
    const shibaev::Ellipse ellipse{ellipseRadiusX, ellipseRadiusY, ellipsePosition};

    auto inner = std::make_unique< shibaev::PolyCompositeShape >();
    std::unique_ptr< shibaev::Shape > copy(diamond.clone());
    inner->append(copy.get());
    copy.release();

    auto outer = std::make_unique< shibaev::PolyCompositeShape >();
    copy.reset(rectangle.clone());
    outer->append(copy.get());
    copy.release();
    outer->append(inner.get());
    inner.release();

    shibaev::CompositeShape shapes;
    shapes.merge(outer.get());
    outer.release();
    copy.reset(ellipse.clone());
    shapes.append(copy.get());
    copy.release();

    std::cout << "---Before---\n";
    shibaev::resultCout(shapes);

    std::cout << "\nEnter the scaling point (x y) and scale factor: ";
    double x = 0.0;
    double y = 0.0;
    double factor = 0.0;

    if (!(std::cin >> x >> y >> factor)) {
      std::cerr << "Invalid input\n";
      return 1;
    }

    shibaev::scaleShapes(shapes, {x, y}, factor);

    std::cout << "\n---After---\n";
    shibaev::resultCout(shapes);
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}

void shibaev::printFrame(const rectangle_t& frame)
{
  std::cout << frame.width << ' ' << frame.height << "; " << frame.pos.x << ' ' << frame.pos.y << '\n';
}

void shibaev::resultCout(const CompositeShape& shapes)
{
  std::cout << "Area:\n";
  for (std::size_t i = 0; i < shapes.size(); ++i) {
    const double area = shapes.at(i).getArea();
    std::cout << "  Shape " << i + 1 << ": " << area << '\n';
  }

  std::cout << "Sum Area: " << sumArea(shapes) << '\n';
  std::cout << "Frame Rectangle:\n";

  for (std::size_t i = 0; i < shapes.size(); ++i) {
    std::cout << "  Shape " << i + 1 << ": ";
    printFrame(shapes.at(i).getFrameRect());
  }

  std::cout << "General Frame Rectangle: ";
  printFrame(generalFrameRect(shapes));
}
