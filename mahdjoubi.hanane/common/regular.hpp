#ifndef REGULAR_HPP
#define REGULAR_HPP

#include "shape.hpp"
#include <cstddef>

namespace mahdjoubi
{
  class Regular: public Shape
  {
  public:
    Regular(const point_t & center, double radius, std::size_t count);

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(const point_t & pos) override;
    void move(double dx, double dy) override;

    void scale(double factor) override;
    Shape * clone() const override;

  private:
    point_t center_;
    double radius_;
    std::size_t count_;
  };
}

#endif
