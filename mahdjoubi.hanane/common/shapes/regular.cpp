#include "regular.hpp"

#include <cmath>
#include <stdexcept>

mahdjoubi::Regular::Regular(const point_t & center,
    double radius, size_t count):
  center_(center),
  radius_(radius),
  count_(count)
{
  if (!std::isfinite(radius) || radius <= 0.0 || count < 3)
  {
    throw std::invalid_argument("Invalid polygon");
  }
}

double mahdjoubi::Regular::getArea() const
{
  const double pi = std::acos(-1.0);
  return count_ * radius_ * radius_ *
      std::sin(2.0 * pi / count_) / 2.0;
}

mahdjoubi::rectangle_t mahdjoubi::Regular::getFrameRect() const
{
  const double pi = std::acos(-1.0);

  double minX = center_.x + radius_;
  double maxX = minX;
  double minY = center_.y;
  double maxY = minY;

  for (size_t i = 1; i < count_; ++i)
  {
    double angle = 2.0 * pi * i / count_;
    double x = center_.x + radius_ * std::cos(angle);
    double y = center_.y + radius_ * std::sin(angle);

    minX = std::fmin(minX, x);
    maxX = std::fmax(maxX, x);
    minY = std::fmin(minY, y);
    maxY = std::fmax(maxY, y);
  }

  return {
    maxX - minX,
    maxY - minY,
    {(minX + maxX) / 2.0, (minY + maxY) / 2.0}
  };
}

void mahdjoubi::Regular::move(const point_t & pos)
{
  center_ = pos;
}

void mahdjoubi::Regular::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void mahdjoubi::Regular::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }

  radius_ *= factor;
}
mahdjoubi::Shape * mahdjoubi::Regular::clone() const
{
  return new Regular(*this);
}
