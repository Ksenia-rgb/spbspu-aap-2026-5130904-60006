#include "ellipse.hpp"
#include <stdexcept>
#include <cmath>

namespace sherbakov
{
  Ellipse::Ellipse(double rx, double ry, const point_t& center):
    rx_(rx),
    ry_(ry),
    center_(center)
  {
    if (rx <= 0 || ry <= 0)
    {
      throw std::invalid_argument("Ellipse radii must be positive");
    }
  }

  double Ellipse::getArea() const
  {
    const double PI = std::acos(-1.0);
    return PI * rx_ * ry_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {2 * rx_, 2 * ry_, center_};
  }

  void Ellipse::move(const point_t& p)
  {
    center_ = p;
  }

  void Ellipse::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ellipse::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    rx_ *= k;
    ry_ *= k;
  }
}
