#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"

#include <cstddef>
#include <memory>

class CompositeShape {
public:
  CompositeShape();

  CompositeShape(const CompositeShape& other);

  CompositeShape(CompositeShape&& other) noexcept;

  virtual ~CompositeShape();

  CompositeShape& operator=(const CompositeShape& other);

  CompositeShape& operator=(CompositeShape&& other) noexcept;

  void preappend(const Shape& shape);

  void append(const Shape& shape);

  void add(const Shape& shape, std::size_t index);

  void preappend(CompositeShape& other);

  void preappend(CompositeShape&& other);

  CompositeShape preappend(const CompositeShape& other) const;

  void append(CompositeShape& other);

  void append(CompositeShape&& other);

  CompositeShape append(const CompositeShape& other) const;

  void add(CompositeShape& other, std::size_t index);

  void add(CompositeShape&& other, std::size_t index);

  CompositeShape add(const CompositeShape& other, std::size_t index) const;

  std::size_t merge();

  std::size_t merge() const;

  std::size_t premerge();

  std::size_t premerge() const;

  std::size_t mergeAt(std::size_t index);

  std::size_t mergeAt(std::size_t index) const;

  std::size_t merge(CompositeShape& other);

  std::size_t merge(CompositeShape&& other);

  std::size_t merge(const CompositeShape& other) const;

  std::size_t premerge(CompositeShape& other);

  std::size_t premerge(CompositeShape&& other);

  std::size_t premerge(const CompositeShape& other) const;

  std::size_t mergeAt(CompositeShape& other, std::size_t index);

  std::size_t mergeAt(CompositeShape&& other, std::size_t index);

  std::size_t mergeAt(const CompositeShape& other, std::size_t index) const;

  Shape& first();

  const Shape& first() const;

  Shape& last();

  const Shape& last() const;

  Shape& at(std::size_t index);

  const Shape& at(std::size_t index) const;

  Shape& get(std::size_t index);

  const Shape& get(std::size_t index) const;

  void remove(std::size_t index);

  void dropFirst();

  void dropLast();

  void clear();

  std::size_t size() const noexcept;

  bool empty() const noexcept;

protected:
  std::shared_ptr< Shape >* shapes_;
  std::size_t size_;

private:
  void insertShared(const std::shared_ptr< Shape >& shape, std::size_t index);

  std::size_t mergeShared(const CompositeShape& other, std::size_t index);
};

#endif
