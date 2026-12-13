#include "composite-shape.hpp"
#include "../common/shape-utils.hpp"
#include <stdexcept>
#include <utility>

namespace dortman
{
  CompositeShape::CompositeShape() noexcept:
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    shapes_(nullptr),
    size_(0)
  {
    if (other.empty())
    {
      return;
    }

    shapes_ = new Shape *[other.size_];
    try
    {
      for (; size_ < other.size_; ++size_)
      {
        shapes_[size_] = other.shapes_[size_]->clone();
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this != &other)
    {
      CompositeShape copy(other);
      *this = std::move(copy);
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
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

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Некорректный индекс вставки");
    }

    Shape **new_shapes = new Shape *[size_ + 1];
    try
    {
      new_shapes[index] = shape.clone();
    }
    catch (...)
    {
      delete[] new_shapes;
      throw;
    }

    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    for (std::size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    ++size_;
  }

  Shape &CompositeShape::first()
  {
    return at(0);
  }

  const Shape &CompositeShape::first() const
  {
    return at(0);
  }

  Shape &CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("Составная фигура пуста");
    }
    return get(size_ - 1);
  }

  const Shape &CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("Составная фигура пуста");
    }
    return get(size_ - 1);
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Некорректный индекс фигуры");
    }
    return get(index);
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Некорректный индекс фигуры");
    }
    return get(index);
  }

  Shape &CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Некорректный индекс удаления");
    }

    delete shapes_[index];
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      shapes_[i - 1] = shapes_[i];
    }
    --size_;
    shapes_[size_] = nullptr;

    if (empty())
    {
      delete[] shapes_;
      shapes_ = nullptr;
    }
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("Составная фигура пуста");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    clearShapes(shapes_, size_);
    delete[] shapes_;
    shapes_ = nullptr;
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

  Shape *const *CompositeShape::data() noexcept
  {
    return shapes_;
  }

  const Shape *const *CompositeShape::data() const noexcept
  {
    return shapes_;
  }
}
