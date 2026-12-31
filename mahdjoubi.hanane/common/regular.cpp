#include "regular.hpp"
#include <cmath>
#include <stdexcept>
#include "shape-utils.hpp"

mahdjoubi::Regular::Regular(const point_t & center, double radius, std::size_t count):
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
  const double full = 2.0 * pi;
  const double half = 0.5;
  return count_ * radius_ * radius_ * std::sin(full / count_) * half;
}

mahdjoubi::rectangle_t mahdjoubi::Regular::getFrameRect() const
{
  const double pi = std::acos(-1.0);
  const point_t first = {center_.x + radius_, center_.y};
  point_t low = first;
  point_t high = first;
  const double full = 2.0 * pi;

  for (std::size_t i = 1; i < count_; ++i)
  {
    const double angle = full * i / count_;
    const double x = center_.x + radius_ * std::cos(angle);
    const double y = center_.y + radius_ * std::sin(angle);
    low.x = std::fmin(low.x, x);
    low.y = std::fmin(low.y, y);
    high.x = std::fmax(high.x, x);
    high.y = std::fmax(high.y, y);
  }

  const point_t corners[] = {low, high};
  return makeFrameRect(corners, sizeof(corners) / sizeof(corners[0]));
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
