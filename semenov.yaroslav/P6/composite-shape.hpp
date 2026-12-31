#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <memory>
#include <utility>
#include "../common/shape.hpp"

namespace semenov
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept = default;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape();

    void add(std::size_t index, const Shape& figure);
    CompositeShape add(std::size_t index, const Shape& figure) const;
    void add(std::size_t index, const CompositeShape& other);
    CompositeShape add(std::size_t index, const CompositeShape& other) const;
    void add(std::size_t index, CompositeShape&& other);
    CompositeShape add(std::size_t index, CompositeShape&& other) const;
    void append(const Shape& figure);
    CompositeShape append(const Shape& figure) const;
    void append(const CompositeShape& other);
    CompositeShape append(const CompositeShape& other) const;
    void append(CompositeShape&& other);
    CompositeShape append(CompositeShape&& other) const;
    void preappend(const Shape& figure);
    CompositeShape preappend(const Shape& figure) const;
    void preappend(const CompositeShape& other);
    CompositeShape preappend(const CompositeShape& other) const;
    void preappend(CompositeShape&& other);
    CompositeShape preappend(CompositeShape&& other) const;
    std::size_t mergeAt(std::size_t index, const Shape& figure);
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t index, const Shape& figure) const;
    std::size_t mergeAt(std::size_t index, const CompositeShape& other);
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t index, const CompositeShape& other) const;
    std::size_t mergeAt(std::size_t index, CompositeShape&& other);
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t index, CompositeShape&& other) const;
    std::size_t merge(const Shape& figure);
    std::pair< CompositeShape, std::size_t > merge(const Shape& figure) const;
    std::size_t merge(const CompositeShape& other);
    std::pair< CompositeShape, std::size_t > merge(const CompositeShape& other) const;
    std::size_t merge(CompositeShape&& other);
    std::pair< CompositeShape, std::size_t > merge(CompositeShape&& other) const;
    std::size_t premerge(const Shape& figure);
    std::pair< CompositeShape, std::size_t > premerge(const Shape& figure) const;
    std::size_t premerge(const CompositeShape& other);
    std::pair< CompositeShape, std::size_t > premerge(const CompositeShape& other) const;
    std::size_t premerge(CompositeShape&& other);
    std::pair< CompositeShape, std::size_t > premerge(CompositeShape&& other) const;
    std::size_t merge() noexcept;
    std::pair< CompositeShape, std::size_t > merge() const;

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index) noexcept;
    const Shape& get(std::size_t index) const noexcept;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    using Figure = std::shared_ptr< Shape >;
    std::unique_ptr< Figure[] > figures_;
    CompositeShape snapshot() const;
    bool owns(const CompositeShape& other) const noexcept;
    std::size_t insertFigure(std::size_t index, const Shape& figure, bool unique);
    std::size_t insert(std::size_t index, const CompositeShape& other, bool unique, bool clone);
    std::size_t size_ = 0;
    void checkIndex(std::size_t index) const;
  };
}

#endif
