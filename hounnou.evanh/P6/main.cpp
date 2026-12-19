#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/square.hpp"
#include "composite-shape.hpp"
#include "polymorphic-composite.hpp"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {
  constexpr double zero = 0.0;
  constexpr double one = 1.0;

  constexpr std::size_t firstIndex = 0;
  constexpr std::size_t firstFigureNumber = 1;

  constexpr double rectangleWidth = 4.0;
  constexpr double rectangleHeight = 2.0;
  constexpr double rectangleX = 1.0;
  constexpr double rectangleY = 2.0;

  constexpr double squareSide = 3.0;
  constexpr double squareX = 4.0;
  constexpr double squareY = 2.0;

  constexpr double ringOuterRadius = 5.0;
  constexpr double ringInnerRadius = 2.0;
  constexpr double ringX = 3.0;
  constexpr double ringY = -2.0;
}

void printShape(const Shape& shape)
{
  const rectangle_t frame = shape.getFrameRect();

  std::cout << "Area: " << shape.getArea() << '\n';
  std::cout << "Frame rectangle:\n";
  std::cout << "  Width: " << frame.width << '\n';
  std::cout << "  Height: " << frame.height << '\n';
  std::cout << "  Center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
}

void printAll(const CompositeShape& figures)
{
  double totalArea = zero;

  for (std::size_t i = firstIndex; i < figures.size(); ++i) {
    std::cout << "\nFigure " << i + firstFigureNumber << ":\n";
    printShape(figures.at(i));
    totalArea += figures.at(i).getArea();
  }

  std::cout << "\nTotal area: " << totalArea << '\n';
}

void scaleAll(CompositeShape& figures, point_t fixedPoint, double factor)
{
  for (std::size_t i = firstIndex; i < figures.size(); ++i) {
    Shape& shape = figures.at(i);
    const rectangle_t frame = shape.getFrameRect();

    const double dx = (factor - one) * (frame.pos.x - fixedPoint.x);
    const double dy = (factor - one) * (frame.pos.y - fixedPoint.y);

    shape.move(dx, dy);
    shape.scale(factor);
  }
}

int main()
{
  try {
    std::cout << std::fixed << std::setprecision(2);

    const Rectangle rectangle(rectangleWidth, rectangleHeight, {rectangleX, rectangleY});
    const Square square(squareSide, {squareX, squareY});
    const Ring ring(ringOuterRadius, ringInnerRadius, {ringX, ringY});

    PolymorphicComposite innerComposite;
    innerComposite.append(static_cast< const Shape& >(rectangle));
    innerComposite.append(static_cast< const Shape& >(square));

    PolymorphicComposite outerComposite;
    outerComposite.append(static_cast< const Shape& >(ring));
    outerComposite.append(static_cast< const Shape& >(innerComposite));

    CompositeShape figures;
    figures.append(static_cast< const Shape& >(outerComposite));
    figures.append(static_cast< const Shape& >(rectangle));

    std::cout << "===== NESTED POLYMORPHIC COMPOSITES =====\n";
    std::cout << "The outer composite contains a ring and an inner composite.\n";
    std::cout << "The inner composite contains a rectangle and a square.\n";

    std::cout << "\n===== BEFORE SCALING =====\n";
    printAll(figures);

    point_t fixedPoint{};

    std::cout << "\nEnter the fixed point (x y): ";

    if (!(std::cin >> fixedPoint.x >> fixedPoint.y) || !std::isfinite(fixedPoint.x) || !std::isfinite(fixedPoint.y)) {
      throw std::invalid_argument("Invalid point coordinates");
    }

    double factor = zero;

    std::cout << "Enter the scaling factor: ";

    if (!(std::cin >> factor) || !std::isfinite(factor) || factor <= zero) {
      throw std::invalid_argument("Invalid scaling factor");
    }

    scaleAll(figures, fixedPoint, factor);

    std::cout << "\n===== AFTER SCALING =====\n";
    printAll(figures);
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
