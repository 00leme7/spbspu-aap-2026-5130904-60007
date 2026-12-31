#include "composite-shape.hpp"

#include <algorithm>
#include <memory>
#include <stdexcept>
#include <utility>

#include "../common/shape-utils.hpp"

#include <unordered_map>
#include <unordered_set>

CompositeShape::CompositeShape(const CompositeShape& other)
{
  reserve(other.size_);
  std::unordered_map< const Shape*, Pointer > copies;
  for (; size_ < other.size_; ++size_) {
    const Shape* const source = other.data_[size_].get();
    auto& copy = copies[source];
    if (!copy) {
      copy.reset(source->clone());
    }
    data_[size_] = copy;
  }
}

CompositeShape::CompositeShape(CompositeShape&& other) noexcept
{
  swap(other);
}

CompositeShape& CompositeShape::operator=(const CompositeShape& other)
{
  CompositeShape tmp(other);
  swap(tmp);
  return *this;
}

CompositeShape& CompositeShape::operator=(CompositeShape&& other)
{
  if (this != &other) {
    checkSource(other);
    CompositeShape tmp(std::move(other));
    swap(tmp);
  }
  return *this;
}

void CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(data_, other.data_);
  std::swap(size_, other.size_);
  std::swap(cap_, other.cap_);
}

double CompositeShape::getArea() const
{
  double s = 0.0;
  for (std::size_t i = 0; i < size_; ++i) {
    s += data_[i]->getArea();
  }
  return s;
}

rectangle_t CompositeShape::getFrameRect() const
{
  const auto pointers = std::make_unique< Shape*[] >(size_);
  for (std::size_t i{0}; i < size_; ++i) {
    pointers[i] = data_[i].get();
  }
  return totalFrame(pointers.get(), size_);
}

void CompositeShape::add(std::size_t pos, const Shape& s)
{
  if (pos > size_) {
    throw std::out_of_range("CompositeShape::add: bad position");
  }
  Pointer copy(s.clone());
  if (size_ == cap_) {
    reserve(cap_ ? cap_ * 2 : 4);
  }
  std::move_backward(data_.get() + pos, data_.get() + size_, data_.get() + size_ + 1);
  data_[pos] = std::move(copy);
  ++size_;
}

void CompositeShape::prepend(const Shape& s)
{
  preappend(s);
}

Shape& CompositeShape::at(std::size_t i)
{
  if (i >= size_) {
    throw std::out_of_range("CompositeShape::at: index out of range");
  }
  return *data_[i];
}
const Shape& CompositeShape::at(std::size_t i) const
{
  if (i >= size_) {
    throw std::out_of_range("CompositeShape::at: index out of range");
  }
  return *data_[i];
}
Shape& CompositeShape::get(std::size_t i) noexcept
{
  return *data_[i];
}
const Shape& CompositeShape::get(std::size_t i) const noexcept
{
  return *data_[i];
}

Shape& CompositeShape::first()
{
  return at(0);
}
const Shape& CompositeShape::first() const
{
  return at(0);
}
Shape& CompositeShape::last()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape::last: empty");
  }
  return *data_[size_ - 1];
}
const Shape& CompositeShape::last() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape::last: empty");
  }
  return *data_[size_ - 1];
}

void CompositeShape::remove(std::size_t i)
{
  if (i >= size_) {
    throw std::out_of_range("CompositeShape::remove: index out of range");
  }
  std::move(data_.get() + i + 1, data_.get() + size_, data_.get() + i);
  data_[--size_].reset();
}

void CompositeShape::dropFirst()
{
  remove(0);
}

void CompositeShape::dropLast()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape::dropLast: empty");
  }
  remove(size_ - 1);
}

void CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i) {
    data_[i].reset();
  }
  size_ = 0;
}

void CompositeShape::resizeStorage(std::size_t n)
{
  auto fresh = std::make_unique< Pointer[] >(n);
  for (std::size_t i{0}; i < size_; ++i) {
    fresh[i] = std::move(data_[i]);
  }
  data_ = std::move(fresh);
  cap_ = n;
}

void CompositeShape::reserve(std::size_t n)
{
  if (n > cap_) {
    resizeStorage(n);
  }
}

void CompositeShape::shrink()
{
  if (size_ != cap_) {
    resizeStorage(size_);
  }
}

void CompositeShape::checkSource(const CompositeShape& other) const
{
  for (std::size_t i{0}; i < other.size_; ++i) {
    const auto* const child = dynamic_cast< const CompositeShape* >(other.data_[i].get());
    if (child == this) {
      throw std::invalid_argument("Cyclic composite shape");
    }
    if (child) {
      checkSource(*child);
    }
  }
}

CompositeShape CompositeShape::snapshot() const
{
  CompositeShape result;
  result.reserve(size_);
  for (; result.size_ < size_; ++result.size_) {
    result.data_[result.size_] = data_[result.size_];
  }
  return result;
}

std::size_t CompositeShape::insertGroup(std::size_t index, const CompositeShape& other, bool unique)
{
  if (index > size_) {
    throw std::out_of_range("Invalid insertion index");
  }
  checkSource(other);
  CompositeShape result;
  const std::size_t count{size_ + other.size_};
  result.reserve(std::max(cap_, count));
  std::unordered_set< const Shape* > existing;
  std::unordered_set< const Shape* > used;
  if (unique) {
    for (std::size_t i{0}; i < size_; ++i) {
      existing.insert(data_[i].get());
    }
  }
  const auto insert = [&](const Pointer& item)
  {
    if (!unique || used.insert(item.get()).second) {
      result.data_[result.size_++] = item;
    }
  };
  for (std::size_t i{0}; i <= size_; ++i) {
    if (i == index) {
      for (std::size_t j{0}; j < other.size_; ++j) {
        if (!existing.count(other.data_[j].get())) {
          insert(other.data_[j]);
        }
      }
    }
    if (i < size_) {
      insert(data_[i]);
    }
  }
  swap(result);
  return count - size_;
}

CompositeShape CompositeShape::add(std::size_t index, const Shape& shape) const
{
  CompositeShape result = snapshot();
  result.add(index, shape);
  return result;
}

void CompositeShape::add(std::size_t index, const CompositeShape& other)
{
  insertGroup(index, other, false);
}

CompositeShape CompositeShape::add(std::size_t index, const CompositeShape& other) const
{
  CompositeShape result = snapshot();
  result.add(index, other);
  return result;
}

void CompositeShape::add(std::size_t index, CompositeShape&& other)
{
  insertGroup(index, other, false);
  if (this != &other) {
    other.clear();
  }
}

CompositeShape CompositeShape::add(std::size_t index, CompositeShape&& other) const
{
  CompositeShape result = snapshot();
  result.add(index, std::move(other));
  return result;
}

void CompositeShape::append(const Shape& shape)
{
  add(size(), shape);
}

CompositeShape CompositeShape::append(const Shape& shape) const
{
  return add(size(), shape);
}

void CompositeShape::append(const CompositeShape& other)
{
  add(size(), other);
}

CompositeShape CompositeShape::append(const CompositeShape& other) const
{
  return add(size(), other);
}

void CompositeShape::append(CompositeShape&& other)
{
  add(size(), std::move(other));
}

CompositeShape CompositeShape::append(CompositeShape&& other) const
{
  return add(size(), std::move(other));
}

void CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

CompositeShape CompositeShape::preappend(const Shape& shape) const
{
  return add(0, shape);
}

void CompositeShape::preappend(const CompositeShape& other)
{
  add(0, other);
}

CompositeShape CompositeShape::preappend(const CompositeShape& other) const
{
  return add(0, other);
}

void CompositeShape::preappend(CompositeShape&& other)
{
  add(0, std::move(other));
}

CompositeShape CompositeShape::preappend(CompositeShape&& other) const
{
  return add(0, std::move(other));
}

std::size_t CompositeShape::mergeAt(std::size_t index, const Shape& shape)
{
  CompositeShape single;
  for (std::size_t i{0}; i < size_; ++i) {
    if (data_[i].get() == &shape) {
      single.reserve(1);
      single.data_[single.size_++] = data_[i];
      return mergeAt(index, single);
    }
  }
  single.append(shape);
  return mergeAt(index, single);
}

CompositeShape::MergeResult CompositeShape::mergeAt(std::size_t index, const Shape& shape) const
{
  CompositeShape result = snapshot();
  const std::size_t removed = result.mergeAt(index, shape);
  return {std::move(result), removed};
}

std::size_t CompositeShape::mergeAt(std::size_t index, const CompositeShape& other)
{
  return insertGroup(index, other, true);
}

CompositeShape::MergeResult CompositeShape::mergeAt(std::size_t index, const CompositeShape& other) const
{
  CompositeShape result = snapshot();
  const std::size_t removed = result.mergeAt(index, other);
  return {std::move(result), removed};
}

std::size_t CompositeShape::mergeAt(std::size_t index, CompositeShape&& other)
{
  const std::size_t removed = insertGroup(index, other, true);
  if (this != &other) {
    other.clear();
  }
  return removed;
}

CompositeShape::MergeResult CompositeShape::mergeAt(std::size_t index, CompositeShape&& other) const
{
  CompositeShape result = snapshot();
  const std::size_t removed = result.mergeAt(index, std::move(other));
  return {std::move(result), removed};
}

std::size_t CompositeShape::merge(const Shape& shape)
{
  return mergeAt(size(), shape);
}

CompositeShape::MergeResult CompositeShape::merge(const Shape& shape) const
{
  return mergeAt(size(), shape);
}

std::size_t CompositeShape::merge(const CompositeShape& other)
{
  return mergeAt(size(), other);
}

CompositeShape::MergeResult CompositeShape::merge(const CompositeShape& other) const
{
  return mergeAt(size(), other);
}

std::size_t CompositeShape::merge(CompositeShape&& other)
{
  return mergeAt(size(), std::move(other));
}

CompositeShape::MergeResult CompositeShape::merge(CompositeShape&& other) const
{
  return mergeAt(size(), std::move(other));
}

std::size_t CompositeShape::premerge(const Shape& shape)
{
  return mergeAt(0, shape);
}

CompositeShape::MergeResult CompositeShape::premerge(const Shape& shape) const
{
  return mergeAt(0, shape);
}

std::size_t CompositeShape::premerge(const CompositeShape& other)
{
  return mergeAt(0, other);
}

CompositeShape::MergeResult CompositeShape::premerge(const CompositeShape& other) const
{
  return mergeAt(0, other);
}

std::size_t CompositeShape::premerge(CompositeShape&& other)
{
  return mergeAt(0, std::move(other));
}

CompositeShape::MergeResult CompositeShape::premerge(CompositeShape&& other) const
{
  return mergeAt(0, std::move(other));
}

std::size_t CompositeShape::merge()
{
  return insertGroup(size(), CompositeShape{}, true);
}

CompositeShape::MergeResult CompositeShape::merge() const
{
  CompositeShape result = snapshot();
  const std::size_t removed = result.merge();
  return {std::move(result), removed};
}
