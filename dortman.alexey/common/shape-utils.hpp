#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <ostream>
#include "shape.hpp"

namespace dortman
{
  void scaleShapeAroundPoint(Shape & shape, const point_t & anchor, double k);
  void scaleAll(Shape * const * shapes, std::size_t count, const point_t & anchor, double k);

  double getTotalArea(const Shape * const * shapes, std::size_t count);
  rectangle_t getTotalFrameRect(const Shape * const * shapes, std::size_t count);

  void printRect(std::ostream & out, const rectangle_t & rect);
  void printReport(std::ostream & out, const Shape * const * shapes, std::size_t count);

  void clearShapes(Shape ** shapes, std::size_t count) noexcept;
}

#endif
