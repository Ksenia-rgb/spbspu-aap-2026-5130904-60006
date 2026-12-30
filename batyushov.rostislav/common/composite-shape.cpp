#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>

batyushov::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

batyushov::CompositeShape::CompositeShape(const CompositeShape & other):
  shapes_(std::make_unique< std::unique_ptr< Shape >[] >(other.size_)),
  size_(other.size_)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes_[i] = other.shapes_[i]->clone();
  }
}

batyushov::CompositeShape::CompositeShape(CompositeShape && other) noexcept:
  shapes_(std::move(other.shapes_)),
  size_(std::exchange(other.size_, 0))
{}

batyushov::CompositeShape & batyushov::CompositeShape::operator=(const CompositeShape & other)
{
  CompositeShape temp(other);
  swap(temp);
  return *this;
}

batyushov::CompositeShape & batyushov::CompositeShape::operator=(CompositeShape && other) noexcept
{
  CompositeShape temp(std::move(other));
  swap(temp);
  return *this;
}

batyushov::Shape & batyushov::CompositeShape::operator[](std::size_t index) noexcept
{
  return get(index);
}

const batyushov::Shape & batyushov::CompositeShape::operator[](std::size_t index) const noexcept
{
  return get(index);
}

void batyushov::CompositeShape::preappend(std::unique_ptr< Shape > shape)
{
  add(0, std::move(shape));
}

void batyushov::CompositeShape::append(std::unique_ptr< Shape > shape)
{
  add(size_, std::move(shape));
}

void batyushov::CompositeShape::add(std::size_t index, std::unique_ptr< Shape > shape)
{
  if (!shape)
  {
    throw std::invalid_argument("нельзя добавить пустую фигуру");
  }
  if (index > size_)
  {
    throw std::out_of_range("недопустимая позиция вставки");
  }
  auto shapes = std::make_unique< std::unique_ptr< Shape >[] >(size_ + 1);
  for (std::size_t i = 0; i < index; ++i)
  {
    shapes[i] = std::move(shapes_[i]);
  }
  shapes[index] = std::move(shape);
  for (std::size_t i = index; i < size_; ++i)
  {
    shapes[i + 1] = std::move(shapes_[i]);
  }
  shapes_ = std::move(shapes);
  ++size_;
}

batyushov::Shape & batyushov::CompositeShape::first() noexcept
{
  return get(0);
}

const batyushov::Shape & batyushov::CompositeShape::first() const noexcept
{
  return get(0);
}

batyushov::Shape & batyushov::CompositeShape::last() noexcept
{
  return get(size_ - 1);
}

const batyushov::Shape & batyushov::CompositeShape::last() const noexcept
{
  return get(size_ - 1);
}

batyushov::Shape & batyushov::CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return get(index);
}

const batyushov::Shape & batyushov::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return get(index);
}

batyushov::Shape & batyushov::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const batyushov::Shape & batyushov::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void batyushov::CompositeShape::remove(std::size_t index)
{
  checkIndex(index);
  erase(index);
}

void batyushov::CompositeShape::dropFirst() noexcept
{
  if (!empty())
  {
    erase(0);
  }
}

void batyushov::CompositeShape::dropLast() noexcept
{
  if (!empty())
  {
    erase(size_ - 1);
  }
}

void batyushov::CompositeShape::clear() noexcept
{
  shapes_.reset();
  size_ = 0;
}

std::size_t batyushov::CompositeShape::size() const noexcept
{
  return size_;
}

bool batyushov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void batyushov::CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("недопустимый индекс фигуры");
  }
}

void batyushov::CompositeShape::erase(std::size_t index) noexcept
{
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = std::move(shapes_[i]);
  }
  --size_;
  shapes_[size_].reset();
}

void batyushov::CompositeShape::swap(CompositeShape & other) noexcept
{
  shapes_.swap(other.shapes_);
  std::swap(size_, other.size_);
}
