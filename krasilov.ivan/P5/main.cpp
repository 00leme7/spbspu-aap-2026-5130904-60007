#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "shape.hpp"

namespace
{
  const double PI{std::acos(-1.0)};
}

class Rectangle: public Shape
{
public:
  Rectangle(double width, double height, const point_t& center):
    width_{width},
    height_{height},
    center_{center}
  {
    if (width <= 0.0
      || height <= 0.0)
    {
      throw std::invalid_argument("Rectangle: width and height must be positive");
    }
  }

  double getArea() const override
  {
    return width_ * height_;
  }

  rectangle_t getFrameRect() const override
  {
    return {width_, height_, center_};
  }

  void move(const point_t& p) override
  {
    center_ = p;
  }

  void move(double dx, double dy) override
  {
    center_.x += dx;
    center_.y += dy;
  }

  void scale(double k) override
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Rectangle: scale factor must be positive");
    }
    width_ *= k;
    height_ *= k;
  }

private:
  double width_;
  double height_;
  point_t center_;
};

// Square with sides parallel to the axes.
// The center is the intersection point of the diagonals.
class Square: public Shape
{
public:
  Square(double side, const point_t& center):
    side_{side},
    center_{center}
  {
    if (side <= 0.0)
    {
      throw std::invalid_argument("Square: side must be positive");
    }
  }

  // Creates a square from its left bottom corner.
  static Square fromCorner(double side, const point_t& leftBottom)
  {
    return Square(side, {leftBottom.x + side / 2.0, leftBottom.y + side / 2.0});
  }

  double getArea() const override
  {
    return side_ * side_;
  }

  rectangle_t getFrameRect() const override
  {
    return {side_, side_, center_};
  }

  void move(const point_t& p) override
  {
    center_ = p;
  }

  void move(double dx, double dy) override
  {
    center_.x += dx;
    center_.y += dy;
  }

  void scale(double k) override
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Square: scale factor must be positive");
    }
    side_ *= k;
  }

private:
  double side_;
  point_t center_;
};

// Ring made of two concentric circles.
// The center is the common center of the circles.
class Ring: public Shape
{
public:
  Ring(double outerRadius, double innerRadius, const point_t& center):
    outerR_{outerRadius},
    innerR_{innerRadius},
    center_{center}
  {
    if (innerRadius <= 0.0
      || outerRadius <= innerRadius)
    {
      throw std::invalid_argument("Ring: need 0 < inner radius < outer radius");
    }
  }

  double getArea() const override
  {
    return PI * (outerR_ * outerR_ - innerR_ * innerR_);
  }

  rectangle_t getFrameRect() const override
  {
    return {2.0 * outerR_, 2.0 * outerR_, center_};
  }

  void move(const point_t& p) override
  {
    center_ = p;
  }

  void move(double dx, double dy) override
  {
    center_.x += dx;
    center_.y += dy;
  }

  void scale(double k) override
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Ring: scale factor must be positive");
    }
    outerR_ *= k;
    innerR_ *= k;
  }

private:
  double outerR_;
  double innerR_;
  point_t center_;
};

void isoScale(Shape * shape, const point_t& p, double k)
{
  if (!shape)
  {
    throw std::invalid_argument("isoScale: null shape");
  }
  if (k <= 0.0)
  {
    throw std::invalid_argument("isoScale: scale factor must be positive");
  }
  const point_t before{shape->getFrameRect().pos};
  shape->move(p);
  shape->scale(k);
  shape->move((before.x - p.x) * k, (before.y - p.y) * k);
}

rectangle_t totalFrame(Shape * const * shapes, std::size_t n)
{
  if (!shapes || n == 0)
  {
    return {0.0, 0.0, {0.0, 0.0}};
  }

  double left{0.0};
  double right{0.0};
  double bottom{0.0};
  double top{0.0};

  for (std::size_t i{0}; i < n; ++i)
  {
    if (!shapes[i])
    {
      continue;
    }
    const rectangle_t r{shapes[i]->getFrameRect()};
    const double l{r.pos.x - r.width / 2.0};
    const double rr{r.pos.x + r.width / 2.0};
    const double b{r.pos.y - r.height / 2.0};
    const double t{r.pos.y + r.height / 2.0};

    if (i == 0)
    {
      left = l;
      right = rr;
      bottom = b;
      top = t;
    }
    else
    {
      left = std::min(left, l);
      right = std::max(right, rr);
      bottom = std::min(bottom, b);
      top = std::max(top, t);
    }
  }

  return {right - left, top - bottom, {(left + right) / 2.0, (bottom + top) / 2.0}};
}

void printFrame(const rectangle_t& r)
{
  std::cout << "width=" << r.width << " height=" << r.height;
  std::cout << " pos=(" << r.pos.x << ", " << r.pos.y << ")\n";
}

void report(Shape * const * shapes, std::size_t n)
{
  double sum{0.0};
  for (std::size_t i{0}; i < n; ++i)
  {
    if (!shapes[i])
    {
      continue;
    }
    const double area{shapes[i]->getArea()};
    sum += area;
    std::cout << "Shape " << i + 1 << ": area = " << area << ", frame: ";
    printFrame(shapes[i]->getFrameRect());
  }
  std::cout << "Total area = " << sum << "\n";
  std::cout << "Total frame: ";
  printFrame(totalFrame(shapes, n));
}

void freeShapes(Shape ** shapes, std::size_t n)
{
  if (!shapes)
  {
    return;
  }
  for (std::size_t i{0}; i < n; ++i)
  {
    delete shapes[i];
    shapes[i] = nullptr;
  }
}

int main()
{
  const std::size_t N{5};
  Shape * shapes[N]{};

  try
  {
    shapes[0] = new Rectangle(4.0, 2.0, {0.0, 0.0});
    shapes[1] = new Square(3.0, {5.0, 1.0});
    shapes[2] = new Square(Square::fromCorner(2.0, {-4.0, -3.0}));
    shapes[3] = new Ring(3.0, 1.0, {2.0, -5.0});
    shapes[4] = new Ring(2.0, 1.5, {-6.0, 4.0});
  }
  catch (const std::exception& e)
  {
    std::cerr << "Cannot create shape: " << e.what() << "\n";
    freeShapes(shapes, N);
    return 1;
  }

  std::cout << "Before scaling:\n";
  report(shapes, N);

  point_t p{0.0, 0.0};
  double k{0.0};
  if (!(std::cin >> p.x >> p.y >> k))
  {
    std::cerr << "Unexpected input\n";
    freeShapes(shapes, N);
    return 1;
  }
  if (k <= 0.0)
  {
    std::cerr << "Scale factor must be positive\n";
    freeShapes(shapes, N);
    return 1;
  }

  try
  {
    for (std::size_t i{0}; i < N; ++i)
    {
      isoScale(shapes[i], p, k);
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << "Scaling failed: " << e.what() << "\n";
    freeShapes(shapes, N);
    return 1;
  }

  std::cout << "After scaling:\n";
  report(shapes, N);

  freeShapes(shapes, N);
  return 0;
}
