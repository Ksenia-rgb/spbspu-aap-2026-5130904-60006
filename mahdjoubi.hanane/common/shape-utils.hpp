#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <iosfwd>
#include "shape.hpp"

namespace mahdjoubi
{
  rectangle_t makeFrameRect(const point_t * points, std::size_t size);
  void scaleAt(Shape & shape, const point_t & point, double factor);
  void printShape(std::ostream & output, const Shape & shape);
}

#endif
