#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

namespace repina {
  struct Shape;
  class CompositeShape {
  public:
    CompositeShape() = default;
    CompositeShape(const CompositeShape &);
    CompositeShape(CompositeShape &&) noexcept;
    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other);
    void append(Shape *shape);
    void preappend(Shape *shape);
    void add(Shape *shape, std::size_t index);
    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;
    Shape &get(std::size_t index);
    const Shape &get(std::size_t index) const;
    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();
    std::size_t size() const;
    bool empty() const;
    ~CompositeShape();

  private:
    std::size_t length_ = 0;
    Shape **arr_ = nullptr;
  };
}
#endif

