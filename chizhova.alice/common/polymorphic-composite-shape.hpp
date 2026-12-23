#ifndef POLYMORPHIC_COMPOSITE_SHAPE_HPP
#define POLYMORPHIC_COMPOSITE_SHAPE_HPP

#include "composite-shape.hpp"

namespace chizhova
{
  class PolymorphicCompositeShape final: public Shape, public CompositeShape
  {
  public:
    std::unique_ptr< Shape > clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& position) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
  };
}

#endif
