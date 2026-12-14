#include "bubble.hpp"

#include <cmath>
#include <stdexcept>

batyushov::Bubble::Bubble(const point_t & pos, const point_t & circleCenter, double radius):
  pos_(pos),
  offset_{circleCenter.x - pos.x, circleCenter.y - pos.y},
  radius_(radius)
{
  if (radius <= 0.0)
  {
    throw std::invalid_argument("радиус должен быть положительным");
  }
  const double distance = std::hypot(offset_.x, offset_.y);
  if (distance <= 0.0)
  {
    throw std::invalid_argument("центр фигуры не должен совпадать с центром окружности");
  }
  if (distance >= radius)
  {
    throw std::invalid_argument("центр фигуры должен лежать строго внутри круга");
  }
}

double batyushov::Bubble::getArea() const
{
  const double pi = 3.14159265358979323846;
  return pi * radius_ * radius_;
}

batyushov::rectangle_t batyushov::Bubble::getFrameRect() const
{
  const point_t center = {pos_.x + offset_.x, pos_.y + offset_.y};
  const double diameter = radius_ + radius_;
  return {diameter, diameter, center};
}

void batyushov::Bubble::move(const point_t & target)
{
  pos_ = target;
}

void batyushov::Bubble::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void batyushov::Bubble::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("коэффициент масштабирования должен быть положительным");
  }
  radius_ *= factor;
  offset_.x *= factor;
  offset_.y *= factor;
}

std::unique_ptr< batyushov::Shape > batyushov::Bubble::clone() const
{
  return std::make_unique< Bubble >(*this);
}
