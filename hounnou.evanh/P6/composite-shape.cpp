#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>
#include <vector>

CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(new std::shared_ptr< Shape >[other.size_]),
  size_(0)
{
  try {
    for (; size_ < other.size_; ++size_) {
      shapes_[size_] = std::shared_ptr< Shape >(other.shapes_[size_]->clone());
    }
  } catch (...) {
    delete[] shapes_;
    shapes_ = nullptr;
    throw;
  }
}

CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

CompositeShape::~CompositeShape()
{
  clear();
}

CompositeShape& CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other) {
    CompositeShape temporary(other);
    std::swap(shapes_, temporary.shapes_);
    std::swap(size_, temporary.size_);
  }

  return *this;
}

CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other) {
    clear();

    shapes_ = other.shapes_;
    size_ = other.size_;

    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  return *this;
}

void CompositeShape::preappend(const Shape& shape)
{
  add(shape, 0);
}

void CompositeShape::append(const Shape& shape)
{
  add(shape, size_);
}

void CompositeShape::add(const Shape& shape, std::size_t index)
{
  if (index > size_) {
    throw std::out_of_range("Invalid insertion index");
  }

  const std::shared_ptr< Shape > new_shape(shape.clone());
  insertShared(new_shape, index);
}

void CompositeShape::preappend(CompositeShape& other)
{
  add(other, 0);
}

void CompositeShape::preappend(CompositeShape&& other)
{
  add(std::move(other), 0);
}

CompositeShape CompositeShape::preappend(const CompositeShape& other) const
{
  CompositeShape result(*this);

  for (std::size_t i = 0; i < other.size_; ++i) {
    result.add(other.at(i), i);
  }

  return result;
}

void CompositeShape::append(CompositeShape& other)
{
  add(other, size_);
}

void CompositeShape::append(CompositeShape&& other)
{
  add(std::move(other), size_);
}

CompositeShape CompositeShape::append(const CompositeShape& other) const
{
  CompositeShape result(*this);

  for (std::size_t i = 0; i < other.size_; ++i) {
    result.append(other.at(i));
  }

  return result;
}

void CompositeShape::add(CompositeShape& other, std::size_t index)
{
  if (index > size_) {
    throw std::out_of_range("Invalid insertion index");
  }

  if (other.empty()) {
    return;
  }

  const std::vector< std::shared_ptr< Shape > > copied_shapes(other.shapes_, other.shapes_ + other.size_);

  std::shared_ptr< Shape >* const new_shapes = new std::shared_ptr< Shape >[size_ + copied_shapes.size()];

  for (std::size_t i = 0; i < index; ++i) {
    new_shapes[i] = shapes_[i];
  }

  for (std::size_t i = 0; i < copied_shapes.size(); ++i) {
    new_shapes[index + i] = copied_shapes[i];
  }

  for (std::size_t i = index; i < size_; ++i) {
    new_shapes[copied_shapes.size() + i] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  size_ += copied_shapes.size();
}

void CompositeShape::add(CompositeShape&& other, std::size_t index)
{
  if (index > size_) {
    throw std::out_of_range("Invalid insertion index");
  }

  if (this == &other || other.empty()) {
    return;
  }

  add(other, index);
  other.clear();
}

CompositeShape CompositeShape::add(const CompositeShape& other, std::size_t index) const
{
  if (index > size_) {
    throw std::out_of_range("Invalid insertion index");
  }

  CompositeShape result(*this);

  for (std::size_t i = 0; i < other.size_; ++i) {
    result.add(other.at(i), index + i);
  }

  return result;
}

std::size_t CompositeShape::merge()
{
  return mergeAt(0);
}

std::size_t CompositeShape::merge() const
{
  std::size_t duplicates = 0;

  for (std::size_t i = 0; i < size_; ++i) {
    for (std::size_t j = 0; j < i; ++j) {
      if (shapes_[i].get() == shapes_[j].get()) {
        ++duplicates;
        break;
      }
    }
  }

  return duplicates;
}

std::size_t CompositeShape::premerge()
{
  return mergeAt(0);
}

std::size_t CompositeShape::premerge() const
{
  return merge();
}

std::size_t CompositeShape::mergeAt(std::size_t index)
{
  if (index > size_) {
    throw std::out_of_range("Invalid merge index");
  }

  std::size_t duplicates = 0;

  for (std::size_t i = index; i < size_;) {
    bool duplicate = false;

    for (std::size_t j = 0; j < i; ++j) {
      if (shapes_[i].get() == shapes_[j].get()) {
        duplicate = true;
        break;
      }
    }

    if (duplicate) {
      remove(i);
      ++duplicates;
    } else {
      ++i;
    }
  }

  return duplicates;
}

std::size_t CompositeShape::mergeAt(std::size_t index) const
{
  if (index > size_) {
    throw std::out_of_range("Invalid merge index");
  }

  std::size_t duplicates = 0;

  for (std::size_t i = index; i < size_; ++i) {
    for (std::size_t j = 0; j < i; ++j) {
      if (shapes_[i].get() == shapes_[j].get()) {
        ++duplicates;
        break;
      }
    }
  }

  return duplicates;
}

std::size_t CompositeShape::merge(CompositeShape& other)
{
  if (this == &other) {
    return merge();
  }

  return mergeShared(other, size_);
}

std::size_t CompositeShape::merge(CompositeShape&& other)
{
  if (this == &other) {
    return merge();
  }

  const std::size_t duplicates = mergeShared(other, size_);
  other.clear();

  return duplicates;
}

std::size_t CompositeShape::merge(const CompositeShape& other) const
{
  return mergeAt(other, size_);
}

std::size_t CompositeShape::premerge(CompositeShape& other)
{
  if (this == &other) {
    return premerge();
  }

  return mergeShared(other, 0);
}

std::size_t CompositeShape::premerge(CompositeShape&& other)
{
  if (this == &other) {
    return premerge();
  }

  const std::size_t duplicates = mergeShared(other, 0);
  other.clear();

  return duplicates;
}

std::size_t CompositeShape::premerge(const CompositeShape& other) const
{
  return mergeAt(other, 0);
}

std::size_t CompositeShape::mergeAt(CompositeShape& other, std::size_t index)
{
  if (this == &other) {
    return mergeAt(index);
  }

  return mergeShared(other, index);
}

std::size_t CompositeShape::mergeAt(CompositeShape&& other, std::size_t index)
{
  if (this == &other) {
    return mergeAt(index);
  }

  const std::size_t duplicates = mergeShared(other, index);
  other.clear();

  return duplicates;
}

std::size_t CompositeShape::mergeAt(const CompositeShape& other, std::size_t index) const
{
  if (index > size_) {
    throw std::out_of_range("Invalid merge index");
  }

  std::size_t duplicates = 0;

  for (std::size_t i = 0; i < other.size_; ++i) {
    bool found = false;

    for (std::size_t j = 0; j < size_; ++j) {
      if (other.shapes_[i].get() == shapes_[j].get()) {
        found = true;
        break;
      }
    }

    for (std::size_t j = 0; !found && j < i; ++j) {
      if (other.shapes_[i].get() == other.shapes_[j].get()) {
        found = true;
      }
    }

    if (found) {
      ++duplicates;
    }
  }

  return duplicates;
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
    throw std::out_of_range("CompositeShape is empty");
  }

  return *shapes_[size_ - 1];
}

const Shape& CompositeShape::last() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }

  return *shapes_[size_ - 1];
}

Shape& CompositeShape::at(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Invalid access index");
  }

  return *shapes_[index];
}

const Shape& CompositeShape::at(std::size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("Invalid access index");
  }

  return *shapes_[index];
}

Shape& CompositeShape::get(std::size_t index)
{
  return at(index);
}

const Shape& CompositeShape::get(std::size_t index) const
{
  return at(index);
}

void CompositeShape::remove(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Invalid removal index");
  }

  for (std::size_t i = index; i + 1 < size_; ++i) {
    shapes_[i] = std::move(shapes_[i + 1]);
  }

  shapes_[size_ - 1].reset();
  --size_;

  if (size_ == 0) {
    delete[] shapes_;
    shapes_ = nullptr;
  }
}

void CompositeShape::dropFirst()
{
  remove(0);
}

void CompositeShape::dropLast()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }

  remove(size_ - 1);
}

void CompositeShape::clear()
{
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t CompositeShape::size() const noexcept
{
  return size_;
}

bool CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void CompositeShape::insertShared(const std::shared_ptr< Shape >& shape, std::size_t index)
{
  if (index > size_) {
    throw std::out_of_range("Invalid insertion index");
  }

  std::shared_ptr< Shape >* const new_shapes = new std::shared_ptr< Shape >[size_ + 1];

  for (std::size_t i = 0; i < index; ++i) {
    new_shapes[i] = shapes_[i];
  }

  new_shapes[index] = shape;

  for (std::size_t i = index; i < size_; ++i) {
    new_shapes[i + 1] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

std::size_t CompositeShape::mergeShared(const CompositeShape& other, std::size_t index)
{
  if (index > size_) {
    throw std::out_of_range("Invalid merge index");
  }

  if (other.empty()) {
    return 0;
  }

  const std::vector< std::shared_ptr< Shape > > copied_shapes(other.shapes_, other.shapes_ + other.size_);

  std::size_t duplicates = 0;
  std::size_t insertion_index = index;

  for (std::size_t i = 0; i < copied_shapes.size(); ++i) {
    bool found = false;

    for (std::size_t j = 0; j < size_; ++j) {
      if (shapes_[j].get() == copied_shapes[i].get()) {
        found = true;
        break;
      }
    }

    for (std::size_t j = 0; !found && j < i; ++j) {
      if (copied_shapes[j].get() == copied_shapes[i].get()) {
        found = true;
      }
    }

    if (found) {
      ++duplicates;
    } else {
      insertShared(copied_shapes[i], insertion_index);
      ++insertion_index;
    }
  }

  return duplicates;
}
