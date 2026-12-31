#include "composite-shape.hpp"
#include <utility>

namespace shibaev {
  void CompositeShape::add(Shape* shape, std::size_t index)
  {
    insertShape(shape, index, false);
  }

  CompositeShape CompositeShape::add(Shape* shape, std::size_t index) const
  {
    CompositeShape copy = share();
    copy.add(shape, index);
    return copy;
  }

  void CompositeShape::add(const CompositeShape& other, std::size_t index)
  {
    insertBlock(other.shapes_.get(), other.size_, index, false);
  }

  CompositeShape CompositeShape::add(const CompositeShape& other, std::size_t index) const
  {
    CompositeShape copy = share();
    copy.add(other, index);
    return copy;
  }

  void CompositeShape::add(CompositeShape&& other, std::size_t index)
  {
    insertMoved(std::move(other), index, false);
  }

  CompositeShape CompositeShape::add(CompositeShape&& other, std::size_t index) const
  {
    if (this == &other) {
      return add(static_cast< const CompositeShape& >(other), index);
    }
    CompositeShape copy = share();
    copy.add(std::move(other), index);
    return copy;
  }

  std::size_t CompositeShape::mergeAt(Shape* shape, std::size_t index)
  {
    return insertShape(shape, index, true);
  }

  CompositeShape::MergeResult CompositeShape::mergeAt(Shape* shape, std::size_t index) const
  {
    CompositeShape copy = share();
    const std::size_t skipped = copy.mergeAt(shape, index);
    return {std::move(copy), skipped};
  }

  std::size_t CompositeShape::mergeAt(const CompositeShape& other, std::size_t index)
  {
    return insertBlock(other.shapes_.get(), other.size_, index, true);
  }

  CompositeShape::MergeResult CompositeShape::mergeAt(const CompositeShape& other, std::size_t index) const
  {
    CompositeShape copy = share();
    const std::size_t skipped = copy.mergeAt(other, index);
    return {std::move(copy), skipped};
  }

  std::size_t CompositeShape::mergeAt(CompositeShape&& other, std::size_t index)
  {
    return insertMoved(std::move(other), index, true);
  }

  CompositeShape::MergeResult CompositeShape::mergeAt(CompositeShape&& other, std::size_t index) const
  {
    if (this == &other) {
      return mergeAt(static_cast< const CompositeShape& >(other), index);
    }
    CompositeShape copy = share();
    const std::size_t skipped = copy.mergeAt(std::move(other), index);
    return {std::move(copy), skipped};
  }

  std::size_t CompositeShape::mergeAt()
  {
    return insertBlock(nullptr, 0, 0, true);
  }

  CompositeShape::MergeResult CompositeShape::mergeAt() const
  {
    CompositeShape copy = share();
    const std::size_t skipped = copy.mergeAt();
    return {std::move(copy), skipped};
  }

  void CompositeShape::append(Shape* shape)
  {
    add(shape, size_);
  }

  CompositeShape CompositeShape::append(Shape* shape) const
  {
    return add(shape, size_);
  }

  void CompositeShape::append(const CompositeShape& other)
  {
    add(other, size_);
  }

  CompositeShape CompositeShape::append(const CompositeShape& other) const
  {
    return add(other, size_);
  }

  void CompositeShape::append(CompositeShape&& other)
  {
    add(std::move(other), size_);
  }

  CompositeShape CompositeShape::append(CompositeShape&& other) const
  {
    return add(std::move(other), size_);
  }

  std::size_t CompositeShape::merge(Shape* shape)
  {
    return mergeAt(shape, size_);
  }

  CompositeShape::MergeResult CompositeShape::merge(Shape* shape) const
  {
    return mergeAt(shape, size_);
  }

  std::size_t CompositeShape::merge(const CompositeShape& other)
  {
    return mergeAt(other, size_);
  }

  CompositeShape::MergeResult CompositeShape::merge(const CompositeShape& other) const
  {
    return mergeAt(other, size_);
  }

  std::size_t CompositeShape::merge(CompositeShape&& other)
  {
    return mergeAt(std::move(other), size_);
  }

  CompositeShape::MergeResult CompositeShape::merge(CompositeShape&& other) const
  {
    return mergeAt(std::move(other), size_);
  }

  std::size_t CompositeShape::merge()
  {
    return mergeAt();
  }

  CompositeShape::MergeResult CompositeShape::merge() const
  {
    return mergeAt();
  }

  void CompositeShape::preappend(Shape* shape)
  {
    add(shape, 0);
  }

  CompositeShape CompositeShape::preappend(Shape* shape) const
  {
    return add(shape, 0);
  }

  void CompositeShape::preappend(const CompositeShape& other)
  {
    add(other, 0);
  }

  CompositeShape CompositeShape::preappend(const CompositeShape& other) const
  {
    return add(other, 0);
  }

  void CompositeShape::preappend(CompositeShape&& other)
  {
    add(std::move(other), 0);
  }

  CompositeShape CompositeShape::preappend(CompositeShape&& other) const
  {
    return add(std::move(other), 0);
  }

  std::size_t CompositeShape::premerge(Shape* shape)
  {
    return mergeAt(shape, 0);
  }

  CompositeShape::MergeResult CompositeShape::premerge(Shape* shape) const
  {
    return mergeAt(shape, 0);
  }

  std::size_t CompositeShape::premerge(const CompositeShape& other)
  {
    return mergeAt(other, 0);
  }

  CompositeShape::MergeResult CompositeShape::premerge(const CompositeShape& other) const
  {
    return mergeAt(other, 0);
  }

  std::size_t CompositeShape::premerge(CompositeShape&& other)
  {
    return mergeAt(std::move(other), 0);
  }

  CompositeShape::MergeResult CompositeShape::premerge(CompositeShape&& other) const
  {
    return mergeAt(std::move(other), 0);
  }

  std::size_t CompositeShape::premerge()
  {
    return mergeAt();
  }

  CompositeShape::MergeResult CompositeShape::premerge() const
  {
    return mergeAt();
  }
}
