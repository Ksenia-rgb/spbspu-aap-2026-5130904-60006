#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <memory>
#include "shape.hpp"

namespace batyushov
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape & other);
    CompositeShape(CompositeShape && other) noexcept;
    CompositeShape & operator=(const CompositeShape & other);
    CompositeShape & operator=(CompositeShape && other) noexcept;
    // Индекс не проверяется: при index >= size() поведение не определено
    Shape & operator[](std::size_t index) noexcept;
    const Shape & operator[](std::size_t index) const noexcept;

    // Бросают std::invalid_argument, если shape пуст
    void preappend(std::unique_ptr< Shape > shape);
    void append(std::unique_ptr< Shape > shape);
    // Дополнительно бросает std::out_of_range, если index > size()
    void add(std::size_t index, std::unique_ptr< Shape > shape);

    // Для пустой составной фигуры поведение first и last не определено
    Shape & first() noexcept;
    const Shape & first() const noexcept;
    Shape & last() noexcept;
    const Shape & last() const noexcept;

    // Бросает std::out_of_range, если index >= size()
    Shape & at(std::size_t index);
    const Shape & at(std::size_t index) const;
    // Индекс не проверяется: при index >= size() поведение не определено
    Shape & get(std::size_t index) noexcept;
    const Shape & get(std::size_t index) const noexcept;

    // Бросает std::out_of_range, если index >= size()
    void remove(std::size_t index);
    // Для пустой составной фигуры ничего не делают
    void dropFirst() noexcept;
    void dropLast() noexcept;
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    std::unique_ptr< std::unique_ptr< Shape >[] > shapes_;
    std::size_t size_;

    void checkIndex(std::size_t index) const;
    void erase(std::size_t index) noexcept;
    void swap(CompositeShape & other) noexcept;
  };
}

#endif
