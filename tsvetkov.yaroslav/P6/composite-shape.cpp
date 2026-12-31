#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

namespace tsvetkov
{
  CompositeShape::CompositeShape():
    shapes_{nullptr},
    size_{0}
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_{nullptr},
    size_{0}
  {
    insertCopies(0, other.shapes_, other.size_);
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_{other.shapes_},
    size_{other.size_}
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape copy(other);
      *this = std::move(copy);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      shapes_ = other.shapes_;
      size_ = other.size_;
      other.shapes_ = nullptr;
      other.size_ = 0;
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  bool CompositeShape::has(const Shape* shape) const
  {
    for (std::size_t i = 0; i < size_; i++)
    {
      if (shapes_[i] == shape)
      {
        return true;
      }
    }
    return false;
  }

  void CompositeShape::insertPtrs(std::size_t index, Shape** ptrs, std::size_t n)
  {
    if (index > size_)
    {
      throw std::out_of_range("Индекс за пределами составной фигуры");
    }
    Shape** const buf = new Shape*[size_ + n];
    for (std::size_t i = 0; i < index; i++)
    {
      buf[i] = shapes_[i];
    }
    for (std::size_t i = 0; i < n; i++)
    {
      buf[index + i] = ptrs[i];
    }
    for (std::size_t i = index; i < size_; i++)
    {
      buf[i + n] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = buf;
    size_ += n;
  }

  void CompositeShape::insertCopies(std::size_t index, const Shape* const* shapes, std::size_t n)
  {
    if (index > size_)
    {
      throw std::out_of_range("Индекс за пределами составной фигуры");
    }
    if (n == 0)
    {
      return;
    }
    Shape** const copies = new Shape*[n];
    std::size_t made = 0;
    try
    {
      for (std::size_t i = 0; i < n; i++)
      {
        copies[i] = shapes[i]->clone();
        made++;
      }
      insertPtrs(index, copies, n);
    }
    catch (...)
    {
      for (std::size_t i = 0; i < made; i++)
      {
        delete copies[i];
      }
      delete[] copies;
      throw;
    }
    delete[] copies;
  }

  std::size_t CompositeShape::dedup()
  {
    std::size_t k = 0;
    for (std::size_t i = 0; i < size_; i++)
    {
      bool found = false;
      for (std::size_t j = 0; j < k; j++)
      {
        if (shapes_[j] == shapes_[i])
        {
          found = true;
        }
      }
      if (!found)
      {
        shapes_[k] = shapes_[i];
        k++;
      }
    }
    const std::size_t dups = size_ - k;
    size_ = k;
    return dups;
  }

  void CompositeShape::add(const Shape& shape, std::size_t index)
  {
    const Shape* const ptrs[1] = {&shape};
    insertCopies(index, ptrs, 1);
  }

  void CompositeShape::add(const CompositeShape& other, std::size_t index)
  {
    insertCopies(index, other.shapes_, other.size_);
  }

  void CompositeShape::add(CompositeShape&& other, std::size_t index)
  {
    if (&other == this)
    {
      add(other, index);
      return;
    }
    insertPtrs(index, other.shapes_, other.size_);
    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape CompositeShape::add(const Shape& shape, std::size_t index) const
  {
    CompositeShape result(*this);
    result.add(shape, index);
    return result;
  }

  CompositeShape CompositeShape::add(const CompositeShape& other, std::size_t index) const
  {
    CompositeShape result(*this);
    result.add(other, index);
    return result;
  }

  CompositeShape CompositeShape::add(CompositeShape&& other, std::size_t index) const
  {
    CompositeShape result(*this);
    result.add(std::move(other), index);
    return result;
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(shape, size_);
  }

  void CompositeShape::append(const CompositeShape& other)
  {
    add(other, size_);
  }

  void CompositeShape::append(CompositeShape&& other)
  {
    add(std::move(other), size_);
  }

  CompositeShape CompositeShape::append(const Shape& shape) const
  {
    return add(shape, size_);
  }

  CompositeShape CompositeShape::append(const CompositeShape& other) const
  {
    return add(other, size_);
  }

  CompositeShape CompositeShape::append(CompositeShape&& other) const
  {
    return add(std::move(other), size_);
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(shape, 0);
  }

  void CompositeShape::preappend(const CompositeShape& other)
  {
    add(other, 0);
  }

  void CompositeShape::preappend(CompositeShape&& other)
  {
    add(std::move(other), 0);
  }

  CompositeShape CompositeShape::preappend(const Shape& shape) const
  {
    return add(shape, 0);
  }

  CompositeShape CompositeShape::preappend(const CompositeShape& other) const
  {
    return add(other, 0);
  }

  CompositeShape CompositeShape::preappend(CompositeShape&& other) const
  {
    return add(std::move(other), 0);
  }

  std::size_t CompositeShape::mergeAt(const Shape& shape, std::size_t index)
  {
    if (has(&shape))
    {
      return 1;
    }
    add(shape, index);
    return 0;
  }

  std::size_t CompositeShape::mergeAt(const CompositeShape& other, std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("Индекс за пределами составной фигуры");
    }
    if (other.size_ == 0)
    {
      return 0;
    }
    const Shape** const found = new const Shape*[other.size_];
    std::size_t k = 0;
    for (std::size_t i = 0; i < other.size_; i++)
    {
      bool dup = has(other.shapes_[i]);
      for (std::size_t j = 0; j < k; j++)
      {
        if (found[j] == other.shapes_[i])
        {
          dup = true;
        }
      }
      if (!dup)
      {
        found[k] = other.shapes_[i];
        k++;
      }
    }
    try
    {
      insertCopies(index, found, k);
    }
    catch (...)
    {
      delete[] found;
      throw;
    }
    delete[] found;
    return other.size_ - k;
  }

  std::size_t CompositeShape::mergeAt(CompositeShape&& other, std::size_t index)
  {
    const std::size_t dups = mergeAt(other, index);
    if (&other != this)
    {
      other.clear();
    }
    return dups;
  }

  std::size_t CompositeShape::mergeAt()
  {
    return dedup();
  }

  CompositeShape CompositeShape::mergeAt(const Shape& shape, std::size_t index, std::size_t& dups) const
  {
    CompositeShape result(*this);
    dups = 0;
    if (has(&shape))
    {
      dups = 1;
      return result;
    }
    result.add(shape, index);
    return result;
  }

  CompositeShape CompositeShape::mergeAt(const CompositeShape& other, std::size_t index, std::size_t& dups) const
  {
    if (index > size_)
    {
      throw std::out_of_range("Индекс за пределами составной фигуры");
    }
    CompositeShape result(*this);
    dups = 0;
    for (std::size_t i = 0; i < other.size_; i++)
    {
      bool dup = has(other.shapes_[i]);
      for (std::size_t j = 0; j < i; j++)
      {
        if (other.shapes_[j] == other.shapes_[i])
        {
          dup = true;
        }
      }
      if (dup)
      {
        dups++;
      }
      else
      {
        result.add(*other.shapes_[i], index + i - dups);
      }
    }
    return result;
  }

  CompositeShape CompositeShape::mergeAt(CompositeShape&& other, std::size_t index, std::size_t& dups) const
  {
    CompositeShape result = mergeAt(other, index, dups);
    other.clear();
    return result;
  }

  CompositeShape CompositeShape::mergeAt(std::size_t& dups) const
  {
    CompositeShape result;
    dups = 0;
    for (std::size_t i = 0; i < size_; i++)
    {
      bool dup = false;
      for (std::size_t j = 0; j < i; j++)
      {
        if (shapes_[j] == shapes_[i])
        {
          dup = true;
        }
      }
      if (dup)
      {
        dups++;
      }
      else
      {
        result.append(*shapes_[i]);
      }
    }
    return result;
  }

  std::size_t CompositeShape::merge(const Shape& shape)
  {
    return mergeAt(shape, size_);
  }

  std::size_t CompositeShape::merge(const CompositeShape& other)
  {
    return mergeAt(other, size_);
  }

  std::size_t CompositeShape::merge(CompositeShape&& other)
  {
    return mergeAt(std::move(other), size_);
  }

  std::size_t CompositeShape::merge()
  {
    return mergeAt();
  }

  CompositeShape CompositeShape::merge(const Shape& shape, std::size_t& dups) const
  {
    return mergeAt(shape, size_, dups);
  }

  CompositeShape CompositeShape::merge(const CompositeShape& other, std::size_t& dups) const
  {
    return mergeAt(other, size_, dups);
  }

  CompositeShape CompositeShape::merge(CompositeShape&& other, std::size_t& dups) const
  {
    return mergeAt(std::move(other), size_, dups);
  }

  CompositeShape CompositeShape::merge(std::size_t& dups) const
  {
    return mergeAt(dups);
  }

  std::size_t CompositeShape::premerge(const Shape& shape)
  {
    return mergeAt(shape, 0);
  }

  std::size_t CompositeShape::premerge(const CompositeShape& other)
  {
    return mergeAt(other, 0);
  }

  std::size_t CompositeShape::premerge(CompositeShape&& other)
  {
    return mergeAt(std::move(other), 0);
  }

  std::size_t CompositeShape::premerge()
  {
    return mergeAt();
  }

  CompositeShape CompositeShape::premerge(const Shape& shape, std::size_t& dups) const
  {
    return mergeAt(shape, 0, dups);
  }

  CompositeShape CompositeShape::premerge(const CompositeShape& other, std::size_t& dups) const
  {
    return mergeAt(other, 0, dups);
  }

  CompositeShape CompositeShape::premerge(CompositeShape&& other, std::size_t& dups) const
  {
    return mergeAt(std::move(other), 0, dups);
  }

  CompositeShape CompositeShape::premerge(std::size_t& dups) const
  {
    return mergeAt(dups);
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Индекс за пределами составной фигуры");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Индекс за пределами составной фигуры");
    }
    return *shapes_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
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
    return at(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Индекс за пределами составной фигуры");
    }
    Shape* const shape = shapes_[index];
    size_ = size_ - 1;
    for (std::size_t i = index; i < size_; i++)
    {
      shapes_[i] = shapes_[i + 1];
    }
    if (!has(shape))
    {
      delete shape;
    }
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    dedup();
    for (std::size_t i = 0; i < size_; i++)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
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
