#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "shape.hpp"

namespace mahdjoubi
{
  class CompositeShape: public Shape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape & other);
    CompositeShape(CompositeShape && other) noexcept;
    ~CompositeShape() override;

    CompositeShape & operator=(const CompositeShape & other);
    CompositeShape & operator=(CompositeShape && other) noexcept;

    void add(const Shape & shape);
    void remove(std::size_t index);
    std::size_t size() const noexcept;
    const Shape & at(std::size_t index) const;

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(const point_t & pos) override;
    void move(double dx, double dy) override;

    void scale(double factor) override;
    Shape * clone() const override;

  private:
    Shape ** shapes_;
    std::size_t size_;
    std::size_t capacity_;

    void reserve(std::size_t capacity);
    void swap(CompositeShape & other) noexcept;
  };
}

#endif
