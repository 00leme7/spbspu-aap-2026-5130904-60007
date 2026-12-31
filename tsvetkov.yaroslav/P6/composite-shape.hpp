#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include <cstddef>
#include "../common/shape.hpp"

namespace tsvetkov
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape();

    void add(const Shape& shape, std::size_t index);
    void add(const CompositeShape& other, std::size_t index);
    void add(CompositeShape&& other, std::size_t index);
    CompositeShape add(const Shape& shape, std::size_t index) const;
    CompositeShape add(const CompositeShape& other, std::size_t index) const;
    CompositeShape add(CompositeShape&& other, std::size_t index) const;

    void append(const Shape& shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    CompositeShape append(const Shape& shape) const;
    CompositeShape append(const CompositeShape& other) const;
    CompositeShape append(CompositeShape&& other) const;

    void preappend(const Shape& shape);
    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);
    CompositeShape preappend(const Shape& shape) const;
    CompositeShape preappend(const CompositeShape& other) const;
    CompositeShape preappend(CompositeShape&& other) const;

    std::size_t mergeAt(const Shape& shape, std::size_t index);
    std::size_t mergeAt(const CompositeShape& other, std::size_t index);
    std::size_t mergeAt(CompositeShape&& other, std::size_t index);
    std::size_t mergeAt();
    CompositeShape mergeAt(const Shape& shape, std::size_t index, std::size_t& dups) const;
    CompositeShape mergeAt(const CompositeShape& other, std::size_t index, std::size_t& dups) const;
    CompositeShape mergeAt(CompositeShape&& other, std::size_t index, std::size_t& dups) const;
    CompositeShape mergeAt(std::size_t& dups) const;

    std::size_t merge(const Shape& shape);
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);
    std::size_t merge();
    CompositeShape merge(const Shape& shape, std::size_t& dups) const;
    CompositeShape merge(const CompositeShape& other, std::size_t& dups) const;
    CompositeShape merge(CompositeShape&& other, std::size_t& dups) const;
    CompositeShape merge(std::size_t& dups) const;

    std::size_t premerge(const Shape& shape);
    std::size_t premerge(const CompositeShape& other);
    std::size_t premerge(CompositeShape&& other);
    std::size_t premerge();
    CompositeShape premerge(const Shape& shape, std::size_t& dups) const;
    CompositeShape premerge(const CompositeShape& other, std::size_t& dups) const;
    CompositeShape premerge(CompositeShape&& other, std::size_t& dups) const;
    CompositeShape premerge(std::size_t& dups) const;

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

    std::size_t size() const;
    bool empty() const;

  private:
    Shape** shapes_;
    std::size_t size_;

    bool has(const Shape* shape) const;
    void insertPtrs(std::size_t index, Shape** ptrs, std::size_t n);
    void insertCopies(std::size_t index, const Shape* const* shapes, std::size_t n);
    std::size_t dedup();
  };
}

#endif
