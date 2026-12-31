#include "composite-shape.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace shibaev {
  CompositeShape::CompositeShape() noexcept:
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    CompositeShape()
  {
    if (other.empty()) {
      return;
    }
    auto next = std::make_unique< ShapePtr[] >(other.size_);
    for (std::size_t i = 0; i < other.size_; ++i) {
      std::size_t j = 0;
      while (j < i && other.shapes_[j] != other.shapes_[i]) {
        ++j;
      }
      if (j == i) {
        next[i].reset(other.shapes_[i]->clone());
      } else {
        next[i] = next[j];
      }
    }
    shapes_ = std::move(next);
    size_ = other.size_;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    CompositeShape copy(other);
    return *this = std::move(copy);
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(std::move(other.shapes_)),
    size_(std::exchange(other.size_, 0))
  {}

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other && !other.containsComposite(this)) {
      CompositeShape temp(std::move(other));
      shapes_.swap(temp.shapes_);
      std::swap(size_, temp.size_);
    }
    return *this;
  }

  CompositeShape CompositeShape::share() const
  {
    CompositeShape copy;
    copy.insertBlock(shapes_.get(), size_, 0, false);
    return copy;
  }

  CompositeShape::ShapePtr CompositeShape::findOwner(const Shape* shape) const
  {
    for (std::size_t i = 0; i < size_; ++i) {
      if (shapes_[i].get() == shape) {
        return shapes_[i];
      }
      const auto* const group = dynamic_cast< const CompositeShape* >(shapes_[i].get());
      if (group) {
        const ShapePtr owner = group->findOwner(shape);
        if (owner) {
          return owner;
        }
      }
    }
    return {};
  }

  bool CompositeShape::containsComposite(const CompositeShape* composite) const
  {
    if (this == composite) {
      return true;
    }
    for (std::size_t i = 0; i < size_; ++i) {
      const auto* const group = dynamic_cast< const CompositeShape* >(shapes_[i].get());
      if (group && group->containsComposite(composite)) {
        return true;
      }
    }
    return false;
  }

  void CompositeShape::checkCycle(const Shape* shape) const
  {
    const auto* const group = dynamic_cast< const CompositeShape* >(shape);
    if (group && group->containsComposite(this)) {
      throw std::invalid_argument("A composite shape cannot contain itself");
    }
  }

  void CompositeShape::checkIndex(std::size_t index) const
  {
    if (index > size_) {
      throw std::out_of_range("Index out of range");
    }
  }

  std::size_t CompositeShape::insertShape(Shape* shape, std::size_t index, bool unique)
  {
    checkIndex(index);
    if (!shape) {
      throw std::invalid_argument("Shape must not be null");
    }

    const ShapePtr existing = findOwner(shape);
    if (existing) {
      return insertBlock(&existing, 1, index, unique);
    }

    const auto owner = std::make_shared< std::unique_ptr< Shape > >();
    const ShapePtr entry(owner, shape);
    const std::size_t skipped = insertBlock(&entry, 1, index, unique);
    owner->reset(shape);
    return skipped;
  }

  std::size_t CompositeShape::insertBlock(const ShapePtr* added, std::size_t count, std::size_t index, bool unique)
  {
    checkIndex(index);
    const std::size_t total = size_ + count;
    if (total == 0) {
      return 0;
    }

    auto next = std::make_unique< ShapePtr[] >(total);
    std::size_t kept = 0;
    std::size_t position = 0;
    for (std::size_t i = 0; i < size_; ++i) {
      if (unique && std::find(next.get(), next.get() + kept, shapes_[i]) != next.get() + kept) {
        continue;
      }
      next[kept++] = shapes_[i];
      if (i < index) {
        ++position;
      }
    }

    std::size_t used = kept;
    for (std::size_t i = 0; i < count; ++i) {
      if (unique && std::find(next.get(), next.get() + used, added[i]) != next.get() + used) {
        continue;
      }
      checkCycle(added[i].get());
      next[used++] = added[i];
    }
    std::rotate(next.get() + position, next.get() + kept, next.get() + used);
    shapes_ = std::move(next);
    size_ = used;
    return total - used;
  }

  std::size_t CompositeShape::insertMoved(CompositeShape&& other, std::size_t index, bool unique)
  {
    const std::size_t skipped = insertBlock(other.shapes_.get(), other.size_, index, unique);
    if (this != &other) {
      other.clear();
    }
    return skipped;
  }

  Shape& CompositeShape::last()
  {
    if (size_ == 0) {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (size_ == 0) {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape& CompositeShape::first()
  {
    if (size_ == 0) {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[0];
  }

  const Shape& CompositeShape::first() const
  {
    if (size_ == 0) {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[0];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    for (std::size_t i = index + 1; i < size_; ++i) {
      shapes_[i - 1] = std::move(shapes_[i]);
    }
    shapes_[--size_].reset();
    if (empty()) {
      clear();
    }
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty()) {
      throw std::out_of_range("Composite shape is empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    shapes_.reset();
    size_ = 0;
  }

  std::size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }
}
