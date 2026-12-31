#include "composite-shape.hpp"

#include <stdexcept>
#include <limits>
#include <utility>

namespace semenov
{
  namespace
  {
    bool contains(
        const std::shared_ptr< Shape >& figure, const std::shared_ptr< Shape >* const entries, std::size_t size)
    {
      for (std::size_t i = 0; i < size; ++i)
      {
        if (entries[i] == figure)
        {
          return true;
        }
      }
      return false;
    }
  }

  CompositeShape::CompositeShape(const CompositeShape& other)
  {
    insert(0, other, false, true);
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    figures_(std::move(other.figures_)),
    size_(std::exchange(other.size_, 0))
  {}

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      *this = CompositeShape(other);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other && !other.owns(*this))
    {
      CompositeShape incoming(std::move(other));
      figures_.swap(incoming.figures_);
      std::swap(size_, incoming.size_);
    }
    return *this;
  }

  CompositeShape::~CompositeShape() = default;

  CompositeShape CompositeShape::snapshot() const
  {
    CompositeShape copy;
    copy.insert(0, *this, false, false);
    return copy;
  }

  bool CompositeShape::owns(const CompositeShape& other) const noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      const auto* const nested = dynamic_cast< const CompositeShape* >(figures_[i].get());
      if (nested && (nested == &other || nested->owns(other)))
      {
        return true;
      }
    }
    return false;
  }

  std::size_t CompositeShape::insertFigure(std::size_t index, const Shape& figure, bool unique)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }

    Figure entry;
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (figures_[i].get() == &figure)
      {
        entry = figures_[i];
        break;
      }
    }
    if (!entry)
    {
      entry.reset(figure.clone());
    }
    CompositeShape single;
    single.figures_.reset(new Figure[1]);
    single.figures_[0] = std::move(entry);
    single.size_ = 1;
    return insert(index, single, unique, false);
  }

  std::size_t CompositeShape::insert(std::size_t index, const CompositeShape& other, bool unique, bool clone)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    if (other.empty())
    {
      return unique ? merge() : 0;
    }
    if (other.size_ > std::numeric_limits< std::size_t >::max() - size_)
    {
      throw std::length_error("Too many figures");
    }

    std::unique_ptr< Figure[] > next(new Figure[size_ + other.size_]);
    const std::unique_ptr< Figure[] > copies(clone ? new Figure[other.size_] : nullptr);
    for (std::size_t i = 0; i < index; ++i)
    {
      next[i] = figures_[i];
    }

    std::size_t added = 0;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      const Figure& figure = other.figures_[i];
      if (unique && (contains(figure, figures_.get(), size_) || contains(figure, other.figures_.get(), i)))
      {
        continue;
      }

      if (clone)
      {
        for (std::size_t j = 0; j < i; ++j)
        {
          if (other.figures_[j] == figure)
          {
            copies[i] = copies[j];
            break;
          }
        }
        if (!copies[i])
        {
          copies[i].reset(figure->clone());
        }
      }
      next[index + added++] = clone ? copies[i] : figure;
    }

    for (std::size_t i = index; i < size_; ++i)
    {
      next[i + added] = figures_[i];
    }
    const std::size_t duplicates = other.size_ - added;
    figures_ = std::move(next);
    size_ += added;
    return duplicates + (unique ? merge() : 0);
  }

  void CompositeShape::add(std::size_t index, const Shape& figure)
  {
    insertFigure(index, figure, false);
  }

  CompositeShape CompositeShape::add(std::size_t index, const Shape& figure) const
  {
    CompositeShape result(*this);
    result.add(index, figure);
    return result;
  }

  void CompositeShape::add(std::size_t index, const CompositeShape& other)
  {
    insert(index, other, false, this != &other);
  }

  CompositeShape CompositeShape::add(std::size_t index, const CompositeShape& other) const
  {
    CompositeShape result(*this);
    result.add(index, other);
    return result;
  }

  void CompositeShape::add(std::size_t index, CompositeShape&& other)
  {
    if (other.owns(*this))
    {
      throw std::invalid_argument("Cannot move a composite into a descendant");
    }
    insert(index, other, false, false);
    if (this != &other)
    {
      other.clear();
    }
  }

  CompositeShape CompositeShape::add(std::size_t index, CompositeShape&& other) const
  {
    CompositeShape result(*this);
    result.add(index, std::move(other));
    return result;
  }

  void CompositeShape::append(const Shape& figure)
  {
    add(size_, figure);
  }

  CompositeShape CompositeShape::append(const Shape& figure) const
  {
    CompositeShape result(*this);
    result.append(figure);
    return result;
  }

  void CompositeShape::append(const CompositeShape& other)
  {
    add(size_, other);
  }

  CompositeShape CompositeShape::append(const CompositeShape& other) const
  {
    CompositeShape result(*this);
    result.append(other);
    return result;
  }

  void CompositeShape::append(CompositeShape&& other)
  {
    add(size_, std::move(other));
  }

  CompositeShape CompositeShape::append(CompositeShape&& other) const
  {
    CompositeShape result(*this);
    result.append(std::move(other));
    return result;
  }

  void CompositeShape::preappend(const Shape& figure)
  {
    add(0, figure);
  }

  CompositeShape CompositeShape::preappend(const Shape& figure) const
  {
    CompositeShape result(*this);
    result.preappend(figure);
    return result;
  }

  void CompositeShape::preappend(const CompositeShape& other)
  {
    add(0, other);
  }

  CompositeShape CompositeShape::preappend(const CompositeShape& other) const
  {
    CompositeShape result(*this);
    result.preappend(other);
    return result;
  }

  void CompositeShape::preappend(CompositeShape&& other)
  {
    add(0, std::move(other));
  }

  CompositeShape CompositeShape::preappend(CompositeShape&& other) const
  {
    CompositeShape result(*this);
    result.preappend(std::move(other));
    return result;
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, const Shape& figure)
  {
    return insertFigure(index, figure, true);
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::mergeAt(std::size_t index, const Shape& figure) const
  {
    CompositeShape result = snapshot();
    const std::size_t duplicates = result.insertFigure(index, figure, true);
    return {CompositeShape(result), duplicates};
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, const CompositeShape& other)
  {
    return insert(index, other, true, this != &other);
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::mergeAt(std::size_t index, const CompositeShape& other) const
  {
    CompositeShape result = snapshot();
    const std::size_t duplicates = result.insert(index, other, true, false);
    return {CompositeShape(result), duplicates};
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, CompositeShape&& other)
  {
    if (other.owns(*this))
    {
      throw std::invalid_argument("Cannot move a composite into a descendant");
    }
    const std::size_t duplicates = insert(index, other, true, false);
    if (this != &other)
    {
      other.clear();
    }
    return duplicates;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::mergeAt(std::size_t index, CompositeShape&& other) const
  {
    CompositeShape result(*this);
    CompositeShape source = other.snapshot();
    std::size_t duplicates = 0;
    for (std::size_t i = 0; i < source.size_;)
    {
      if (contains(source.figures_[i], figures_.get(), size_))
      {
        source.remove(i);
        ++duplicates;
      }
      else
      {
        ++i;
      }
    }
    duplicates += result.insert(index, source, true, false);
    if (this != &other)
    {
      other.clear();
    }
    return {std::move(result), duplicates};
  }

  std::size_t CompositeShape::merge(const Shape& figure)
  {
    return mergeAt(size_, figure);
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge(const Shape& figure) const
  {
    return mergeAt(size_, figure);
  }

  std::size_t CompositeShape::merge(const CompositeShape& other)
  {
    return mergeAt(size_, other);
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge(const CompositeShape& other) const
  {
    return mergeAt(size_, other);
  }

  std::size_t CompositeShape::merge(CompositeShape&& other)
  {
    return mergeAt(size_, std::move(other));
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge(CompositeShape&& other) const
  {
    return mergeAt(size_, std::move(other));
  }

  std::size_t CompositeShape::premerge(const Shape& figure)
  {
    return mergeAt(0, figure);
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::premerge(const Shape& figure) const
  {
    return mergeAt(0, figure);
  }

  std::size_t CompositeShape::premerge(const CompositeShape& other)
  {
    return mergeAt(0, other);
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::premerge(const CompositeShape& other) const
  {
    return mergeAt(0, other);
  }

  std::size_t CompositeShape::premerge(CompositeShape&& other)
  {
    return mergeAt(0, std::move(other));
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::premerge(CompositeShape&& other) const
  {
    return mergeAt(0, std::move(other));
  }

  std::size_t CompositeShape::merge() noexcept
  {
    std::size_t duplicates = 0;
    for (std::size_t i = 0; i < size_;)
    {
      if (contains(figures_[i], figures_.get(), i))
      {
        remove(i);
        ++duplicates;
      }
      else
      {
        ++i;
      }
    }
    return duplicates;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge() const
  {
    CompositeShape result(*this);
    const std::size_t duplicates = result.merge();
    return {std::move(result), duplicates};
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
    return at(empty() ? 0 : size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(empty() ? 0 : size_ - 1);
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    checkIndex(index);
    return get(index);
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    checkIndex(index);
    return get(index);
  }

  Shape& CompositeShape::get(std::size_t index) noexcept
  {
    return *figures_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const noexcept
  {
    return *figures_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    checkIndex(index);
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      figures_[i - 1] = std::move(figures_[i]);
    }
    figures_[--size_] = nullptr;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(empty() ? 0 : size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    figures_.reset();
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

  void CompositeShape::checkIndex(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid figure index");
    }
  }
}
