#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"
#include <cstddef>
#include <memory>
#include <utility>

namespace shibaev {
  class CompositeShape {
  public:
    using MergeResult = std::pair< CompositeShape, std::size_t >;

    CompositeShape() noexcept;
    virtual ~CompositeShape() = default;
    CompositeShape(const CompositeShape& other);
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void add(Shape* shape, std::size_t index);
    void add(const CompositeShape& other, std::size_t index);
    void add(CompositeShape&& other, std::size_t index);
    CompositeShape add(Shape* shape, std::size_t index) const;
    CompositeShape add(const CompositeShape& other, std::size_t index) const;
    CompositeShape add(CompositeShape&& other, std::size_t index) const;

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

    std::size_t mergeAt(Shape* shape, std::size_t index);
    std::size_t mergeAt(const CompositeShape& other, std::size_t index);
    std::size_t mergeAt(CompositeShape&& other, std::size_t index);
    std::size_t mergeAt();
    MergeResult mergeAt(Shape* shape, std::size_t index) const;
    MergeResult mergeAt(const CompositeShape& other, std::size_t index) const;
    MergeResult mergeAt(CompositeShape&& other, std::size_t index) const;
    MergeResult mergeAt() const;

    std::size_t merge(Shape* shape);
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);
    std::size_t merge();
    MergeResult merge(Shape* shape) const;
    MergeResult merge(const CompositeShape& other) const;
    MergeResult merge(CompositeShape&& other) const;
    MergeResult merge() const;

    std::size_t premerge(Shape* shape);
    std::size_t premerge(const CompositeShape& other);
    std::size_t premerge(CompositeShape&& other);
    std::size_t premerge();
    MergeResult premerge(Shape* shape) const;
    MergeResult premerge(const CompositeShape& other) const;
    MergeResult premerge(CompositeShape&& other) const;
    MergeResult premerge() const;

    Shape& last();
    const Shape& last() const;
    Shape& first();
    const Shape& first() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;
    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    std::size_t size() const;
    bool empty() const;

  private:
    using ShapePtr = std::shared_ptr< Shape >;

    CompositeShape share() const;
    ShapePtr findOwner(const Shape* shape) const;
    bool containsComposite(const CompositeShape* composite) const;
    void checkCycle(const Shape* shape) const;
    void checkIndex(std::size_t index) const;
    std::size_t insertShape(Shape* shape, std::size_t index, bool unique);
    std::size_t insertBlock(const ShapePtr* added, std::size_t count, std::size_t index, bool unique);
    std::size_t insertMoved(CompositeShape&& other, std::size_t index, bool unique);

    std::unique_ptr< ShapePtr[] > shapes_;
    std::size_t size_;
  };
}

#endif
