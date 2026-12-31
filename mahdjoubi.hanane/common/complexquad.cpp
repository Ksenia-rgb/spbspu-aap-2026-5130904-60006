#include "complexquad.hpp"
#include <cmath>
#include <stdexcept>
#include "shape-utils.hpp"

namespace
{
  double cross(const mahdjoubi::point_t & o, const mahdjoubi::point_t & a, const mahdjoubi::point_t & b)
  {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
  }

  bool isCrossing(const mahdjoubi::point_t & a, const mahdjoubi::point_t & b, const mahdjoubi::point_t & c,
      const mahdjoubi::point_t & d)
  {
    return (cross(a, b, c) * cross(a, b, d) < 0.0) && (cross(c, d, a) * cross(c, d, b) < 0.0);
  }

  double getTriangleArea(const mahdjoubi::point_t & a, const mahdjoubi::point_t & b, const mahdjoubi::point_t & c)
  {
    const double half = 0.5;
    return std::fabs(cross(a, b, c)) * half;
  }
}

mahdjoubi::Complexquad::Complexquad(const point_t & a, const point_t & b, const point_t & c, const point_t & d):
  a_(a),
  b_(b),
  c_(c),
  d_(d)
{
  if (!isCrossing(a_, b_, c_, d_))
  {
    if (!isCrossing(b, c, d, a))
    {
      throw std::invalid_argument("Complexquad sides do not intersect");
    }
    a_ = b;
    b_ = c;
    c_ = d;
    d_ = a;
  }
}

mahdjoubi::point_t mahdjoubi::Complexquad::getCenter() const
{
  const double first = cross(c_, d_, a_);
  const double second = cross(c_, d_, b_);
  const double part = first / (first - second);
  return {a_.x + (b_.x - a_.x) * part, a_.y + (b_.y - a_.y) * part};
}

double mahdjoubi::Complexquad::getArea() const
{
  const point_t center = getCenter();
  return getTriangleArea(center, b_, c_) + getTriangleArea(center, d_, a_);
}

mahdjoubi::rectangle_t mahdjoubi::Complexquad::getFrameRect() const
{
  const point_t points[] = {a_, b_, c_, d_};
  return makeFrameRect(points, sizeof(points) / sizeof(points[0]));
}

void mahdjoubi::Complexquad::move(const point_t & pos)
{
  const point_t center = getCenter();
  move(pos.x - center.x, pos.y - center.y);
}

void mahdjoubi::Complexquad::move(double dx, double dy)
{
  point_t * const points[] = {&a_, &b_, &c_, &d_};
  for (point_t * const point : points)
  {
    point->x += dx;
    point->y += dy;
  }
}

void mahdjoubi::Complexquad::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }

  const point_t center = getCenter();
  point_t * const points[] = {&a_, &b_, &c_, &d_};
  for (point_t * const point : points)
  {
    point->x = center.x + (point->x - center.x) * factor;
    point->y = center.y + (point->y - center.y) * factor;
  }
}

mahdjoubi::Shape * mahdjoubi::Complexquad::clone() const
{
  return new Complexquad(*this);
}
