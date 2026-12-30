#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "shape.hpp"

namespace batyushov
{
  class Xquare: public Shape
  {
  public:
    Xquare(const point_t & pos, double side);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & target) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    std::unique_ptr< Shape > clone() const override;

  private:
    point_t pos_;
    double side_;
  };
}

#endif
