#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>
#include "shape-utils.hpp"

mahdjoubi::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{}

mahdjoubi::CompositeShape::CompositeShape(const CompositeShape &other):
  CompositeShape()
{
  reserve(other.size_);
  for (std::size_t i = 0; i < other.size_; ++i)
  {
    add(*other.shapes_[i]);
  }
}

mahdjoubi::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  CompositeShape()
{
  swap(other);
}

mahdjoubi::CompositeShape::~CompositeShape()
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
}

mahdjoubi::CompositeShape &mahdjoubi::CompositeShape::operator=(const CompositeShape &other)
{
  CompositeShape temp(other);
  swap(temp);
  return *this;
}

mahdjoubi::CompositeShape &mahdjoubi::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  CompositeShape temp(std::move(other));
  swap(temp);
  return *this;
}

void mahdjoubi::CompositeShape::add(const Shape &shape)
{
  shape.getFrameRect();
  if (size_ == capacity_)
  {
    reserve(capacity_ * 2 + 1);
  }
  shapes_[size_] = shape.clone();
  ++size_;
}

void mahdjoubi::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }

  delete shapes_[index];
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
}

std::size_t mahdjoubi::CompositeShape::size() const noexcept
{
  return size_;
}

const mahdjoubi::Shape &mahdjoubi::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return *shapes_[index];
}

double mahdjoubi::CompositeShape::getArea() const
{
  double area = 0.0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    area += shapes_[i]->getArea();
  }
  return area;
}

mahdjoubi::rectangle_t mahdjoubi::CompositeShape::getFrameRect() const
{
  if (size_ == 0)
  {
    throw std::logic_error("Composite shape is empty");
  }

  rectangle_t result = shapes_[0]->getFrameRect();
  for (std::size_t i = 1; i < size_; ++i)
  {
    const rectangle_t next = shapes_[i]->getFrameRect();
    const point_t corners[] = {{result.pos.x - result.width / 2.0, result.pos.y - result.height / 2.0},
        {result.pos.x + result.width / 2.0, result.pos.y + result.height / 2.0},
        {next.pos.x - next.width / 2.0, next.pos.y - next.height / 2.0},
        {next.pos.x + next.width / 2.0, next.pos.y + next.height / 2.0}};
    result = makeFrameRect(corners, sizeof(corners) / sizeof(corners[0]));
  }
  return result;
}

void mahdjoubi::CompositeShape::move(const point_t &pos)
{
  const point_t center = getFrameRect().pos;
  move(pos.x - center.x, pos.y - center.y);
}

void mahdjoubi::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes_[i]->move(dx, dy);
  }
}

void mahdjoubi::CompositeShape::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }

  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < size_; ++i)
  {
    scaleAt(*shapes_[i], center, factor);
  }
}

mahdjoubi::Shape *mahdjoubi::CompositeShape::clone() const
{
  return new CompositeShape(*this);
}

void mahdjoubi::CompositeShape::reserve(std::size_t capacity)
{
  if (capacity <= capacity_)
  {
    return;
  }

  Shape **const shapes = new Shape *[capacity];
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = shapes;
  capacity_ = capacity;
}

void mahdjoubi::CompositeShape::swap(CompositeShape &other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}
