#include "rectangle.hpp"

#include <stdexcept>

mahdjoubi::Rectangle::Rectangle(double width, double height, const point_t& center):
  rect_{ width, height, center }
{
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("Invalid rectangle size");
  }
}

double mahdjoubi::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

mahdjoubi::rectangle_t mahdjoubi::Rectangle::getFrameRect() const
{
  return rect_;
}

void mahdjoubi::Rectangle::move(const point_t& pos)
{
  rect_.pos = pos;
}

void mahdjoubi::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void mahdjoubi::Rectangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }

  rect_.width *= factor;
  rect_.height *= factor;
}
mahdjoubi::Shape * mahdjoubi::Rectangle::clone() const
{
  return new Rectangle(*this);
}
