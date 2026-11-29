#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <stdexcept>

#include "base-types.hpp"
#include "shape.hpp"

namespace proskuryakov {
  class Rectangle: public Shape {
  public:
    Rectangle(const point_t& center, double width, double height):
      center_(center),
      width_(width),
      height_(height)
    {
      if (width <= 0.0 || height <= 0.0) {
        throw std::invalid_argument("Rectangle: width and height must be positive");
      }
    }

    double getArea() const override
    {
      return width_ * height_;
    }

    rectangle_t getFrameRect() const override
    {
      return {width_, height_, center_};
    }

    void move(const point_t& p) override
    {
      center_ = p;
    }

    void move(double dx, double dy) override
    {
      center_.x += dx;
      center_.y += dy;
    }

    void scale(double k) override
    {
      if (k <= 0.0) {
        throw std::invalid_argument("Rectangle: scale factor must be positive");
      }
      width_ *= k;
      height_ *= k;
    }

  private:
    point_t center_;
    double width_;
    double height_;
  };
}

#endif
