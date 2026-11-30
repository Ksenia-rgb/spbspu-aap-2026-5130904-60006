#include "./circle.hpp"

namespace pershinov {
  Circle::Circle(double radius, point_t pos) : radius(radius), pos(pos) {}

  double Circle::getArea() const noexcept {
    const double pi = 3.14159265358979323846;
    return pi * radius * radius;
  }

  rectangle_t Circle::getFrameRect() const noexcept {
    const double diameter = 2 * radius;
    return {diameter, diameter, pos};
  }

  void Circle::move(point_t a) noexcept {
    pos = a;
  }

  void Circle::move(double x, double y) noexcept {
    pos.x += x;
    pos.y += y;
  }

  void Circle::scale(double s) noexcept {
    radius *= s;
  }
}
