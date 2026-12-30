#include "rectangle.hpp"

#include <stdexcept>

batyushov::Rectangle::Rectangle(const point_t & pos, double width, double height):
  pos_(pos),
  width_(width),
  height_(height)
{
  if ((width <= 0.0) || (height <= 0.0))
  {
    throw std::invalid_argument("ширина и высота должны быть положительными");
  }
}

double batyushov::Rectangle::getArea() const
{
  return width_ * height_;
}

batyushov::rectangle_t batyushov::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void batyushov::Rectangle::move(const point_t & target)
{
  pos_ = target;
}

void batyushov::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void batyushov::Rectangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("коэффициент масштабирования должен быть положительным");
  }
  width_ *= factor;
  height_ *= factor;
}

std::unique_ptr< batyushov::Shape > batyushov::Rectangle::clone() const
{
  return std::make_unique< Rectangle >(*this);
}
