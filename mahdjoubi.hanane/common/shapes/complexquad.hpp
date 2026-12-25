#ifndef COMPLEXQUAD_HPP
#define COMPLEXQUAD_HPP

#include <shape.hpp>

namespace mahdjoubi
{
  class Complexquad : public Shape
  {
  public:
    Complexquad(const point_t& center, double width, double height);

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(const point_t& pos) override;
    void move(double dx, double dy) override;

    void scale(double factor) override;
    Shape * clone() const override;

  private:
    point_t center_;
    double width_;
    double height_;
  };
}

#endif
