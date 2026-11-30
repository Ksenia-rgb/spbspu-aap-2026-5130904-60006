#include "triangle.hpp"
#include <cmath>
#include <algorithm>
#include <stdexcept>

namespace sherbakov
{
  Triangle::Triangle(const point_t& a, const point_t& b, const point_t& c):
    a_(a),
    b_(b),
    c_(c)
  {}

  point_t Triangle::getCenter() const
  {
    return {(a_.x + b_.x + c_.x) / 3.0, (a_.y + b_.y + c_.y) / 3.0};
  }

  double Triangle::getArea() const
  {
    return std::abs((a_.x * (b_.y - c_.y) + b_.x * (c_.y - a_.y) + c_.x * (a_.y - b_.y)) / 2.0);
  }

  rectangle_t Triangle::getFrameRect() const
  {
    double minX = std::min({a_.x, b_.x, c_.x});
    double maxX = std::max({a_.x, b_.x, c_.x});
    double minY = std::min({a_.y, b_.y, c_.y});
    double maxY = std::max({a_.y, b_.y, c_.y});

    return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
  }

  void Triangle::move(const point_t& p)
  {
    point_t center = getCenter();
    move(p.x - center.x, p.y - center.y);
  }

  void Triangle::move(double dx, double dy)
  {
    a_.x += dx;
    a_.y += dy;
    b_.x += dx;
    b_.y += dy;
    c_.x += dx;
    c_.y += dy;
  }

  void Triangle::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    point_t center = getCenter();

    a_.x = center.x + (a_.x - center.x) * k;
    a_.y = center.y + (a_.y - center.y) * k;

    b_.x = center.x + (b_.x - center.x) * k;
    b_.y = center.y + (b_.y - center.y) * k;

    c_.x = center.x + (c_.x - center.x) * k;
    c_.y = center.y + (c_.y - center.y) * k;
  }
}
