#include "xquare.hpp"

#include <cmath>
#include <stdexcept>

batyushov::Xquare::Xquare(const point_t & pos, double side):
  pos_(pos),
  side_(side)
{
  if (side <= 0.0)
  {
    throw std::invalid_argument("сторона должна быть положительной");
  }
}

double batyushov::Xquare::getArea() const
{
  return side_ * side_;
}

batyushov::rectangle_t batyushov::Xquare::getFrameRect() const
{
  const double diagonal = std::hypot(side_, side_);
  return {diagonal, diagonal, pos_};
}

void batyushov::Xquare::move(const point_t & target)
{
  pos_ = target;
}

void batyushov::Xquare::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void batyushov::Xquare::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("коэффициент масштабирования должен быть положительным");
  }
  side_ *= factor;
}

std::unique_ptr< batyushov::Shape > batyushov::Xquare::clone() const
{
  return std::make_unique< Xquare >(*this);
}
