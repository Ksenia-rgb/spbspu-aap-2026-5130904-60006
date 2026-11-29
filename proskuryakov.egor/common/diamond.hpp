#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include <stdexcept>

#include "base-types.hpp"
#include "shape.hpp"

namespace proskuryakov {
  class Diamond: public Shape {
  public:
    Diamond(const point_t& center, double horizontal_diagonal, double vertical_diagonal):
      center_(center),
      horizontal_(horizontal_diagonal),
      vertical_(vertical_diagonal)
    {
      if (horizontal_diagonal <= 0.0 || vertical_diagonal <= 0.0) {
        throw std::invalid_argument("Diamond: diagonals must be positive");
      }
    }

    double getArea() const override
    {
      return horizontal_ * vertical_ / 2.0;
    }

    rectangle_t getFrameRect() const override
    {
      return {horizontal_, vertical_, center_};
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
        throw std::invalid_argument("Diamond: scale factor must be positive");
      }
      horizontal_ *= k;
      vertical_ *= k;
    }

  private:
    point_t center_;
    double horizontal_;
    double vertical_;
  };
}

#endif
