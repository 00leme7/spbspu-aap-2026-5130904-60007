#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <memory>
#include <utility>
#include "../common/shape.hpp"

class CompositeShape {
public:
  CompositeShape() noexcept = default;
  CompositeShape(const CompositeShape& other);
  CompositeShape(CompositeShape&& other) noexcept;
  CompositeShape& operator=(const CompositeShape& other);
  CompositeShape& operator=(CompositeShape&& other);
  virtual ~CompositeShape() = default;

  double getArea() const;
  rectangle_t getFrameRect() const;
  void prepend(const Shape& s);
  void add(std::size_t index, const Shape& shape);
  CompositeShape add(std::size_t index, const Shape& shape) const;
  void add(std::size_t index, const CompositeShape& other);
  CompositeShape add(std::size_t index, const CompositeShape& other) const;
  void add(std::size_t index, CompositeShape&& other);
  CompositeShape add(std::size_t index, CompositeShape&& other) const;

  void append(const Shape& shape);
  CompositeShape append(const Shape& shape) const;
  void append(const CompositeShape& other);
  CompositeShape append(const CompositeShape& other) const;
  void append(CompositeShape&& other);
  CompositeShape append(CompositeShape&& other) const;

  void preappend(const Shape& shape);
  CompositeShape preappend(const Shape& shape) const;
  void preappend(const CompositeShape& other);
  CompositeShape preappend(const CompositeShape& other) const;
  void preappend(CompositeShape&& other);
  CompositeShape preappend(CompositeShape&& other) const;

  using MergeResult = std::pair< CompositeShape, std::size_t >;

  std::size_t mergeAt(std::size_t index, const Shape& shape);
  MergeResult mergeAt(std::size_t index, const Shape& shape) const;
  std::size_t mergeAt(std::size_t index, const CompositeShape& other);
  MergeResult mergeAt(std::size_t index, const CompositeShape& other) const;
  std::size_t mergeAt(std::size_t index, CompositeShape&& other);
  MergeResult mergeAt(std::size_t index, CompositeShape&& other) const;

  std::size_t merge(const Shape& shape);
  MergeResult merge(const Shape& shape) const;
  std::size_t merge(const CompositeShape& other);
  MergeResult merge(const CompositeShape& other) const;
  std::size_t merge(CompositeShape&& other);
  MergeResult merge(CompositeShape&& other) const;

  std::size_t premerge(const Shape& shape);
  MergeResult premerge(const Shape& shape) const;
  std::size_t premerge(const CompositeShape& other);
  MergeResult premerge(const CompositeShape& other) const;
  std::size_t premerge(CompositeShape&& other);
  MergeResult premerge(CompositeShape&& other) const;
  std::size_t merge();
  MergeResult merge() const;

  Shape& first();
  const Shape& first() const;
  Shape& last();
  const Shape& last() const;
  Shape& at(std::size_t i);
  const Shape& at(std::size_t i) const;
  Shape& get(std::size_t i) noexcept;
  const Shape& get(std::size_t i) const noexcept;

  void remove(std::size_t i);
  void dropFirst();
  void dropLast();
  void clear() noexcept;

  std::size_t size() const noexcept
  {
    return size_;
  }
  bool empty() const noexcept
  {
    return size_ == 0;
  }
  void reserve(std::size_t n);
  void shrink();
  std::size_t capacity() const noexcept
  {
    return cap_;
  }

private:
  void swap(CompositeShape& other) noexcept;

  using Pointer = std::shared_ptr< Shape >;
  void checkSource(const CompositeShape& other) const;
  std::size_t insertGroup(std::size_t index, const CompositeShape& other, bool unique);
  CompositeShape snapshot() const;
  void resizeStorage(std::size_t n);

  std::unique_ptr< Pointer[] > data_;
  std::size_t size_ = 0;
  std::size_t cap_ = 0;
};

#endif
