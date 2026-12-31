#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include <cstddef>
#include <utility>
#include "../common/shape.hpp"

namespace sapozhkov
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape();

    void add(size_t index, Shape* shape);
    void add(size_t index, const CompositeShape& other);
    void add(size_t index, CompositeShape&& other);
    CompositeShape add(size_t index, Shape* shape) const;
    CompositeShape add(size_t index, const CompositeShape& other) const;
    CompositeShape add(size_t index, CompositeShape&& other) const;

    void append(Shape* shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    CompositeShape append(Shape* shape) const;
    CompositeShape append(const CompositeShape& other) const;
    CompositeShape append(CompositeShape&& other) const;

    void preappend(Shape* shape);
    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);
    CompositeShape preappend(Shape* shape) const;
    CompositeShape preappend(const CompositeShape& other) const;
    CompositeShape preappend(CompositeShape&& other) const;

    size_t mergeAt(size_t index, Shape* shape);
    size_t mergeAt(size_t index, const CompositeShape& other);
    size_t mergeAt(size_t index, CompositeShape&& other);
    std::pair< CompositeShape, size_t > mergeAt(size_t index, Shape* shape) const;
    std::pair< CompositeShape, size_t > mergeAt(size_t index, const CompositeShape& other) const;
    std::pair< CompositeShape, size_t > mergeAt(size_t index, CompositeShape&& other) const;

    size_t merge(Shape* shape);
    size_t merge(const CompositeShape& other);
    size_t merge(CompositeShape&& other);
    std::pair< CompositeShape, size_t > merge(Shape* shape) const;
    std::pair< CompositeShape, size_t > merge(const CompositeShape& other) const;
    std::pair< CompositeShape, size_t > merge(CompositeShape&& other) const;
    size_t merge();
    std::pair< CompositeShape, size_t > merge() const;

    size_t premerge(Shape* shape);
    size_t premerge(const CompositeShape& other);
    size_t premerge(CompositeShape&& other);
    std::pair< CompositeShape, size_t > premerge(Shape* shape) const;
    std::pair< CompositeShape, size_t > premerge(const CompositeShape& other) const;
    std::pair< CompositeShape, size_t > premerge(CompositeShape&& other) const;
    size_t premerge();
    std::pair< CompositeShape, size_t > premerge() const;

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(size_t index);
    const Shape& at(size_t index) const;
    Shape& get(size_t index);
    const Shape& get(size_t index) const;

    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear();
    size_t size() const;
    bool empty() const;
  private:
    Shape** shapes_;
    size_t size_;

    void checkInsertIndex(size_t index) const;
    size_t insert(size_t index, Shape* const* data, size_t count, bool own, bool unique);
    std::pair< CompositeShape, size_t > inserted(
        size_t index, Shape* const* data, size_t count, bool own, bool unique) const;
    size_t deduplicate(bool keep_last);
    std::pair< CompositeShape, size_t > deduplicated(bool keep_last) const;
    void reset(Shape** data, size_t size);
    void release() noexcept;
  };
}

#endif
