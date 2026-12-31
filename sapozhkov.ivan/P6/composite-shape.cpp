#include "composite-shape.hpp"
#include <stdexcept>

namespace
{
  struct Part
  {
    sapozhkov::Shape* const* data;
    size_t size;
    bool own;
  };

  bool contains(sapozhkov::Shape* const* data, size_t size, const sapozhkov::Shape* shape)
  {
    for (size_t i = 0; i < size; ++i)
    {
      if (data[i] == shape)
      {
        return true;
      }
    }
    return false;
  }

  sapozhkov::Shape* produce(Part part, sapozhkov::Shape* const* made, size_t index)
  {
    for (size_t i = 0; i < index; ++i)
    {
      if (part.data[i] == part.data[index] && made[i] != nullptr)
      {
        return made[i];
      }
    }
    return part.own ? part.data[index] : part.data[index]->clone();
  }

  void dispose(Part part, sapozhkov::Shape* const* made, size_t size)
  {
    if (part.own)
    {
      return;
    }
    for (size_t i = 0; i < size; ++i)
    {
      if (made[i] != nullptr && !contains(made, i, made[i]))
      {
        delete made[i];
      }
    }
  }

  size_t combine(Part base, size_t index, Part extra, bool unique, sapozhkov::Shape**& out, size_t& out_size)
  {
    const size_t total = base.size + extra.size;
    sapozhkov::Shape** const made = new sapozhkov::Shape*[total]();
    sapozhkov::Shape** const extra_made = made + base.size;
    size_t skipped = 0;
    try
    {
      for (size_t i = 0; i < base.size; ++i)
      {
        made[i] = produce(base, made, i);
      }
      for (size_t i = 0; i < extra.size; ++i)
      {
        const bool repeat = contains(base.data, base.size, extra.data[i]) || contains(extra.data, i, extra.data[i]);
        if (unique && repeat)
        {
          ++skipped;
        }
        else
        {
          extra_made[i] = produce(extra, extra_made, i);
        }
      }
      sapozhkov::Shape** const result = new sapozhkov::Shape*[total - skipped];
      size_t count = 0;
      for (size_t i = 0; i < index; ++i)
      {
        result[count++] = made[i];
      }
      for (size_t i = 0; i < extra.size; ++i)
      {
        if (extra_made[i] != nullptr)
        {
          result[count++] = extra_made[i];
        }
      }
      for (size_t i = index; i < base.size; ++i)
      {
        result[count++] = made[i];
      }
      delete[] made;
      out = result;
      out_size = count;
      return skipped;
    }
    catch (...)
    {
      dispose(base, made, base.size);
      dispose(extra, extra_made, extra.size);
      delete[] made;
      throw;
    }
  }

  bool isRepeat(Part part, size_t index, bool keep_last)
  {
    if (keep_last)
    {
      return contains(part.data + index + 1, part.size - index - 1, part.data[index]);
    }
    return contains(part.data, index, part.data[index]);
  }

  size_t dedupe(Part part, bool keep_last, sapozhkov::Shape**& out, size_t& out_size)
  {
    size_t kept = 0;
    for (size_t i = 0; i < part.size; ++i)
    {
      if (!isRepeat(part, i, keep_last))
      {
        ++kept;
      }
    }
    sapozhkov::Shape** const result = new sapozhkov::Shape*[kept];
    size_t count = 0;
    try
    {
      for (size_t i = 0; i < part.size; ++i)
      {
        if (!isRepeat(part, i, keep_last))
        {
          result[count] = part.own ? part.data[i] : part.data[i]->clone();
          ++count;
        }
      }
    }
    catch (...)
    {
      for (size_t i = 0; i < count; ++i)
      {
        delete result[i];
      }
      delete[] result;
      throw;
    }
    out = result;
    out_size = count;
    return part.size - count;
  }
}

namespace sapozhkov
{
  CompositeShape::CompositeShape():
    shapes_{nullptr},
    size_{0}
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_{nullptr},
    size_{0}
  {
    combine({other.shapes_, other.size_, false}, other.size_, {nullptr, 0, true}, false, shapes_, size_);
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    CompositeShape copy(other);
    std::swap(shapes_, copy.shapes_);
    std::swap(size_, copy.size_);
    return *this;
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_{other.shapes_},
    size_{other.size_}
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::checkInsertIndex(size_t index) const
  {
    if (index > size_)
    {
      throw std::out_of_range("index out of range");
    }
  }

  size_t CompositeShape::insert(size_t index, Shape* const* data, size_t count, bool own, bool unique)
  {
    checkInsertIndex(index);
    Shape** result = nullptr;
    size_t result_size = 0;
    const size_t skipped = combine({shapes_, size_, true}, index, {data, count, own}, unique, result, result_size);
    reset(result, result_size);
    return skipped;
  }

  std::pair< CompositeShape, size_t > CompositeShape::inserted(
      size_t index, Shape* const* data, size_t count, bool own, bool unique) const
  {
    checkInsertIndex(index);
    CompositeShape result;
    const size_t skipped
        = combine({shapes_, size_, false}, index, {data, count, own}, unique, result.shapes_, result.size_);
    return {std::move(result), skipped};
  }

  size_t CompositeShape::deduplicate(bool keep_last)
  {
    Shape** result = nullptr;
    size_t result_size = 0;
    const size_t removed = dedupe({shapes_, size_, true}, keep_last, result, result_size);
    reset(result, result_size);
    return removed;
  }

  std::pair< CompositeShape, size_t > CompositeShape::deduplicated(bool keep_last) const
  {
    CompositeShape result;
    const size_t removed = dedupe({shapes_, size_, false}, keep_last, result.shapes_, result.size_);
    return {std::move(result), removed};
  }

  void CompositeShape::reset(Shape** data, size_t size)
  {
    delete[] shapes_;
    shapes_ = data;
    size_ = size;
  }

  void CompositeShape::release() noexcept
  {
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  void CompositeShape::add(size_t index, Shape* shape)
  {
    try
    {
      insert(index, &shape, 1, true, false);
    }
    catch (...)
    {
      delete shape;
      throw;
    }
  }

  void CompositeShape::add(size_t index, const CompositeShape& other)
  {
    insert(index, other.shapes_, other.size_, false, false);
  }

  void CompositeShape::add(size_t index, CompositeShape&& other)
  {
    if (&other == this)
    {
      add(index, static_cast< const CompositeShape& >(other));
      return;
    }
    insert(index, other.shapes_, other.size_, true, false);
    other.release();
  }

  CompositeShape CompositeShape::add(size_t index, Shape* shape) const
  {
    try
    {
      return inserted(index, &shape, 1, true, false).first;
    }
    catch (...)
    {
      delete shape;
      throw;
    }
  }

  CompositeShape CompositeShape::add(size_t index, const CompositeShape& other) const
  {
    return inserted(index, other.shapes_, other.size_, false, false).first;
  }

  CompositeShape CompositeShape::add(size_t index, CompositeShape&& other) const
  {
    if (&other == this)
    {
      return add(index, static_cast< const CompositeShape& >(other));
    }
    CompositeShape result = inserted(index, other.shapes_, other.size_, true, false).first;
    other.release();
    return result;
  }

  void CompositeShape::append(Shape* shape)
  {
    add(size_, shape);
  }

  void CompositeShape::append(const CompositeShape& other)
  {
    add(size_, other);
  }

  void CompositeShape::append(CompositeShape&& other)
  {
    add(size_, std::move(other));
  }

  CompositeShape CompositeShape::append(Shape* shape) const
  {
    return add(size_, shape);
  }

  CompositeShape CompositeShape::append(const CompositeShape& other) const
  {
    return add(size_, other);
  }

  CompositeShape CompositeShape::append(CompositeShape&& other) const
  {
    return add(size_, std::move(other));
  }

  void CompositeShape::preappend(Shape* shape)
  {
    add(0, shape);
  }

  void CompositeShape::preappend(const CompositeShape& other)
  {
    add(0, other);
  }

  void CompositeShape::preappend(CompositeShape&& other)
  {
    add(0, std::move(other));
  }

  CompositeShape CompositeShape::preappend(Shape* shape) const
  {
    return add(0, shape);
  }

  CompositeShape CompositeShape::preappend(const CompositeShape& other) const
  {
    return add(0, other);
  }

  CompositeShape CompositeShape::preappend(CompositeShape&& other) const
  {
    return add(0, std::move(other));
  }

  size_t CompositeShape::mergeAt(size_t index, Shape* shape)
  {
    try
    {
      return insert(index, &shape, 1, true, true);
    }
    catch (...)
    {
      if (!contains(shapes_, size_, shape))
      {
        delete shape;
      }
      throw;
    }
  }

  size_t CompositeShape::mergeAt(size_t index, const CompositeShape& other)
  {
    return insert(index, other.shapes_, other.size_, false, true);
  }

  size_t CompositeShape::mergeAt(size_t index, CompositeShape&& other)
  {
    if (&other == this)
    {
      return mergeAt(index, static_cast< const CompositeShape& >(other));
    }
    const size_t skipped = insert(index, other.shapes_, other.size_, true, true);
    other.release();
    return skipped;
  }

  std::pair< CompositeShape, size_t > CompositeShape::mergeAt(size_t index, Shape* shape) const
  {
    try
    {
      return inserted(index, &shape, 1, true, true);
    }
    catch (...)
    {
      if (!contains(shapes_, size_, shape))
      {
        delete shape;
      }
      throw;
    }
  }

  std::pair< CompositeShape, size_t > CompositeShape::mergeAt(size_t index, const CompositeShape& other) const
  {
    return inserted(index, other.shapes_, other.size_, false, true);
  }

  std::pair< CompositeShape, size_t > CompositeShape::mergeAt(size_t index, CompositeShape&& other) const
  {
    if (&other == this)
    {
      return mergeAt(index, static_cast< const CompositeShape& >(other));
    }
    std::pair< CompositeShape, size_t > result = inserted(index, other.shapes_, other.size_, true, true);
    other.release();
    return result;
  }

  size_t CompositeShape::merge(Shape* shape)
  {
    return mergeAt(size_, shape);
  }

  size_t CompositeShape::merge(const CompositeShape& other)
  {
    return mergeAt(size_, other);
  }

  size_t CompositeShape::merge(CompositeShape&& other)
  {
    return mergeAt(size_, std::move(other));
  }

  std::pair< CompositeShape, size_t > CompositeShape::merge(Shape* shape) const
  {
    return mergeAt(size_, shape);
  }

  std::pair< CompositeShape, size_t > CompositeShape::merge(const CompositeShape& other) const
  {
    return mergeAt(size_, other);
  }

  std::pair< CompositeShape, size_t > CompositeShape::merge(CompositeShape&& other) const
  {
    return mergeAt(size_, std::move(other));
  }

  size_t CompositeShape::merge()
  {
    return deduplicate(false);
  }

  std::pair< CompositeShape, size_t > CompositeShape::merge() const
  {
    return deduplicated(false);
  }

  size_t CompositeShape::premerge(Shape* shape)
  {
    return mergeAt(0, shape);
  }

  size_t CompositeShape::premerge(const CompositeShape& other)
  {
    return mergeAt(0, other);
  }

  size_t CompositeShape::premerge(CompositeShape&& other)
  {
    return mergeAt(0, std::move(other));
  }

  std::pair< CompositeShape, size_t > CompositeShape::premerge(Shape* shape) const
  {
    return mergeAt(0, shape);
  }

  std::pair< CompositeShape, size_t > CompositeShape::premerge(const CompositeShape& other) const
  {
    return mergeAt(0, other);
  }

  std::pair< CompositeShape, size_t > CompositeShape::premerge(CompositeShape&& other) const
  {
    return mergeAt(0, std::move(other));
  }

  size_t CompositeShape::premerge()
  {
    return deduplicate(true);
  }

  std::pair< CompositeShape, size_t > CompositeShape::premerge() const
  {
    return deduplicated(true);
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

  Shape& CompositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("index out of range");
    }
    return get(index);
  }

  const Shape& CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("index out of range");
    }
    return get(index);
  }

  Shape& CompositeShape::get(size_t index)
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("index out of range");
    }
    Shape* const removed = shapes_[index];
    Shape** const newShapes = new Shape*[size_ - 1];
    for (size_t i = 0; i < index; ++i)
    {
      newShapes[i] = shapes_[i];
    }
    for (size_t i = index + 1; i < size_; ++i)
    {
      newShapes[i - 1] = shapes_[i];
    }
    reset(newShapes, size_ - 1);
    if (!contains(shapes_, size_, removed))
    {
      delete removed;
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
    for (size_t i = 0; i < size_; ++i)
    {
      if (!contains(shapes_, i, shapes_[i]))
      {
        delete shapes_[i];
      }
    }
    release();
  }

  size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }
}
