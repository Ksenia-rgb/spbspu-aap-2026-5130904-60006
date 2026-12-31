#include "complexquad.hpp"

#include <stdexcept>

mahdjoubi::Complexquad::Complexquad(const point_t& center,
    double width,
    double height):
  center_(center),
  width_(width),
  height_(height)
{
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("Invalid size");
  }
}

double mahdjoubi::Complexquad::getArea() const
{
  return width_ * height_ / 2.0;
}

mahdjoubi::rectangle_t mahdjoubi::Complexquad::getFrameRect() const
{
  return { width_, height_, center_ };
}

void mahdjoubi::Complexquad::move(const point_t& pos)
{
  center_ = pos;
}

void mahdjoubi::Complexquad::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void mahdjoubi::Complexquad::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }

  width_ *= factor;
  height_ *= factor;
}
mahdjoubi::Shape * mahdjoubi::Complexquad::clone() const
{
  return new Complexquad(*this);
}
