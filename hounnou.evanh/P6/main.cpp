#include <composite-shape.hpp>
#include <rectangle.hpp>
#include <ring.hpp>
#include <square.hpp>

#include <cassert>
#include <iostream>
#include <utility>

int main()
{
  try {
    Rectangle rectangle(4.0, 2.0, {0.0, 0.0});
    Square square(3.0, {2.0, 2.0});
    Ring ring(5.0, 2.0, {4.0, 4.0});

    CompositeShape figures;

    assert(figures.empty());

    figures.append(rectangle);
    figures.append(square);
    figures.preappend(ring);

    assert(figures.size() == 3);
    assert(!figures.empty());

    figures.add(square, 1);
    assert(figures.size() == 4);

    figures.first().getArea();
    figures.last().getArea();
    figures.at(0).getArea();
    figures.get(1).getArea();

    figures.remove(1);
    assert(figures.size() == 3);

    figures.dropFirst();
    assert(figures.size() == 2);

    figures.dropLast();
    assert(figures.size() == 1);

    CompositeShape copy(figures);
    assert(copy.size() == 1);

    CompositeShape assigned;
    assigned = figures;
    assert(assigned.size() == 1);

    CompositeShape moved(std::move(assigned));
    assert(moved.size() == 1);
    assert(assigned.empty());

    CompositeShape moveAssigned;
    moveAssigned = std::move(moved);
    assert(moveAssigned.size() == 1);
    assert(moved.empty());

    moveAssigned.clear();
    assert(moveAssigned.empty());

    figures.clear();
    assert(figures.empty());

    std::cout << "All tests passed successfully!" << '\n';
  }
  catch (const std::exception & error) {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
