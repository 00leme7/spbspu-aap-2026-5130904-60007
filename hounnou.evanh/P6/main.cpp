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

  constexpr std::size_t first_index = 0;
  constexpr std::size_t first_figure_number = 1;

  constexpr double rectangle_width = 4.0;
  constexpr double rectangle_height = 2.0;
  constexpr double rectangle_x = 1.0;
  constexpr double rectangle_y = 2.0;

  constexpr double square_side = 3.0;
  constexpr double square_x = 4.0;
  constexpr double square_y = 2.0;

  constexpr double ring_outer_radius = 5.0;
  constexpr double ring_inner_radius = 2.0;
  constexpr double ring_x = 3.0;
  constexpr double ring_y = -2.0;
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
  double total_area = zero;

  for (std::size_t i = first_index; i < figures.size(); ++i) {
    std::cout << "\nFigure " << i + first_figure_number << ":\n";
    printShape(figures.at(i));
    total_area += figures.at(i).getArea();
  }

  std::cout << "\nTotal area: " << total_area << '\n';
}

void scaleAll(CompositeShape& figures, point_t fixed_point, double factor)
{
  for (std::size_t i = first_index; i < figures.size(); ++i) {
    Shape& shape = figures.at(i);
    const rectangle_t frame = shape.getFrameRect();

    const double dx = (factor - one) * (frame.pos.x - fixed_point.x);
    const double dy = (factor - one) * (frame.pos.y - fixed_point.y);

    shape.move(dx, dy);
    shape.scale(factor);
  }
}

int main()
{
  try {
    std::cout << std::fixed << std::setprecision(2);

    const Rectangle rectangle(rectangle_width, rectangle_height, {rectangle_x, rectangle_y});
    const Square square(square_side, {square_x, square_y});
    const Ring ring(ring_outer_radius, ring_inner_radius, {ring_x, ring_y});

    PolymorphicComposite inner_composite;
    inner_composite.append(static_cast< const Shape& >(rectangle));
    inner_composite.append(static_cast< const Shape& >(square));

    PolymorphicComposite outer_composite;
    outer_composite.append(static_cast< const Shape& >(ring));
    outer_composite.append(static_cast< const Shape& >(inner_composite));

    CompositeShape figures;
    figures.append(static_cast< const Shape& >(outer_composite));
    figures.append(static_cast< const Shape& >(rectangle));

    std::cout << "===== NESTED POLYMORPHIC COMPOSITES =====\n";
    std::cout << "The outer composite contains a ring and an inner composite.\n";
    std::cout << "The inner composite contains a rectangle and a square.\n";

    std::cout << "\n===== BEFORE SCALING =====\n";
    printAll(figures);

    point_t fixed_point{};

    std::cout << "\nEnter the fixed point (x y): ";

    if (!(std::cin >> fixed_point.x >> fixed_point.y) || !std::isfinite(fixed_point.x)
        || !std::isfinite(fixed_point.y)) {
      throw std::invalid_argument("Invalid point coordinates");
    }

    double factor = zero;

    std::cout << "Enter the scaling factor: ";

    if (!(std::cin >> factor) || !std::isfinite(factor) || factor <= zero) {
      throw std::invalid_argument("Invalid scaling factor");
    }

    scaleAll(figures, fixed_point, factor);

    std::cout << "\n===== AFTER SCALING =====\n";
    printAll(figures);
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
